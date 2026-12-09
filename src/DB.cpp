#include "DB.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <iostream>
#include <utility>
#include <limits>
#include <QMetaType>
#include <QByteArray>

static int readId(const QVariant& value) {
    // check id before converting to int
    if (value.userType() != QMetaType::Int && value.userType() != QMetaType::LongLong) {
        return 0;
    }
    bool ok = false;
    long long id = value.toLongLong(&ok);
    if (!ok || id <= 0 || id > std::numeric_limits<int>::max()) {
        return 0;
    }
    return static_cast<int>(id);
}

static bool validText(const QSqlQuery& query, int first, int last, const char* table, const QString& encoding) {
    for (int i = first; i <= last; i++) {
        QVariant value = query.value(i);
        QVariant raw = query.value(last + 1 + i - first);
        if (value.isNull() || value.userType() != QMetaType::QString || raw.userType() != QMetaType::QByteArray) {
            std::cerr << "Invalid text in " << table << ", ID: " << query.value(0).toString().toStdString() << '\n';
            return false;
        }
        QString text = value.toString();
        QByteArray bytes = text.toUtf8();
        bool valid = true;
        if (encoding != "UTF-8") {
            // restore utf-16 bytes in the original byte order
            bytes.clear();
            bool high_surrogate = false;
            for (QChar ch : text) {
                if (high_surrogate != ch.isLowSurrogate()) {
                    valid = false;
                }
                high_surrogate = ch.isHighSurrogate();
                char low = static_cast<char>(ch.unicode() & 255);
                char high = static_cast<char>(ch.unicode() >> 8);
                bytes.append(encoding == "UTF-16le" ? low : high);
                bytes.append(encoding == "UTF-16le" ? high : low);
            }
            valid = valid && !high_surrogate;
        }
        // The driver may already have replaced invalid characters. Compare with the stored bytes.
        if (!valid || bytes != raw.toByteArray()) {
            std::cerr << "Invalid text encoding in " << table << ", ID: " << query.value(0).toString().toStdString() << '\n';
            return false;
        }
    }
    return true;
}

bool DB::open(const QString& path) {
    this->db = QSqlDatabase::addDatabase("QSQLITE");
    this->db.setDatabaseName(path);
    if (!this->db.open()) {
        std::cerr << this->db.lastError().text().toStdString() << '\n';
        return false;
    }
    QSqlQuery query(this->db);
    if (!query.exec("PRAGMA foreign_keys = ON")) {
        std::cerr << query.lastError().text().toStdString() << '\n';
        return false;
    }
    return true;
}

bool DB::createTables() {
    const char* tables[] = {
        "CREATE TABLE IF NOT EXISTS students ("
        "id INTEGER PRIMARY KEY CHECK(id BETWEEN 1 AND 2147483647), "
        "name TEXT NOT NULL, "
        "\"group\" TEXT NOT NULL)",

        "CREATE TABLE IF NOT EXISTS projects ("
        "id INTEGER PRIMARY KEY CHECK(id BETWEEN 1 AND 2147483647), "
        "name TEXT NOT NULL, "
        "description TEXT NOT NULL, "
        "deadline TEXT NOT NULL, "
        "status TEXT NOT NULL CHECK(status IN ('New', 'In progress', 'Done')), "
        "result TEXT NOT NULL)",

        "CREATE TABLE IF NOT EXISTS teams ("
        "id INTEGER PRIMARY KEY CHECK(id BETWEEN 1 AND 2147483647), "
        "project_id INTEGER NOT NULL REFERENCES projects(id) ON DELETE CASCADE, "
        "name TEXT NOT NULL, "
        "leader_id INTEGER REFERENCES students(id) ON DELETE SET NULL)",

        "CREATE TABLE IF NOT EXISTS team_students ("
        "team_id INTEGER NOT NULL REFERENCES teams(id) ON DELETE CASCADE, "
        "student_id INTEGER NOT NULL REFERENCES students(id) ON DELETE CASCADE, "
        "PRIMARY KEY(team_id, student_id))",

        "CREATE TABLE IF NOT EXISTS tasks ("
        "id INTEGER PRIMARY KEY CHECK(id BETWEEN 1 AND 2147483647), "
        "project_id INTEGER NOT NULL REFERENCES projects(id) ON DELETE CASCADE, "
        "name TEXT NOT NULL, "
        "description TEXT NOT NULL, "
        "deadline TEXT NOT NULL, "
        "status TEXT NOT NULL CHECK(status IN ('To do', 'In progress', 'Done')), "
        "type TEXT NOT NULL CHECK(type IN ('individual', 'team')))",

        "CREATE TABLE IF NOT EXISTS task_students ("
        "task_id INTEGER NOT NULL REFERENCES tasks(id) ON DELETE CASCADE, "
        "student_id INTEGER NOT NULL REFERENCES students(id) ON DELETE CASCADE, "
        "PRIMARY KEY(task_id, student_id))"
    };

    if (!this->db.transaction()) {
        std::cerr << this->db.lastError().text().toStdString() << '\n';
        return false;
    }
    QSqlQuery query(this->db);
    for (const char* table : tables) {
        if (!query.exec(table)) {
            std::cerr << query.lastError().text().toStdString() << '\n';
            this->db.rollback();
            return false;
        }
    }
    if (!this->db.commit()) {
        std::cerr << this->db.lastError().text().toStdString() << '\n';
        this->db.rollback();
        return false;
    }
    return true;
}

bool DB::error(QSqlQuery& query) {
    if (query.lastError().isValid()) {
        std::cerr << query.lastError().text().toStdString() << '\n';
    }
    else {
        std::cerr << "Invalid database data\n";
    }
    query.finish();
    this->db.rollback();
    return false;
}

bool DB::save(const System& system) {
    if (!system.valid()) {
        std::cerr << "Invalid system data\n";
        return false;
    }
    if (!this->db.transaction()) {
        std::cerr << this->db.lastError().text().toStdString() << '\n';
        return false;
    }
    QSqlQuery query(this->db);
    // delete dependent records first
    const char* tables[] = {"task_students", "team_students", "tasks", "teams", "projects", "students"};
    for (const char* table : tables) {
        if (!query.exec(QString("DELETE FROM ") + table)) {
            return this->error(query);
        }
    }

    if (!query.prepare("INSERT INTO students (id, name, \"group\") VALUES (?, ?, ?)")) {
        return this->error(query);
    }
    for (const Student& student : system.getStudents()) {
        query.bindValue(0, student.getId());
        query.bindValue(1, QString::fromStdString(student.getName()));
        query.bindValue(2, QString::fromStdString(student.getGroup()));
        if (!query.exec()) {
            return this->error(query);
        }
    }

    if (!query.prepare("INSERT INTO projects (id, name, description, deadline, status, result) VALUES (?, ?, ?, ?, ?, ?)")) {
        return this->error(query);
    }
    for (const Project& project : system.getProjects()) {
        query.bindValue(0, project.getId());
        query.bindValue(1, QString::fromStdString(project.getName()));
        query.bindValue(2, QString::fromStdString(project.getDescription()));
        query.bindValue(3, QString::fromStdString(project.getDeadline()));
        query.bindValue(4, QString::fromStdString(project.getStatus()));
        query.bindValue(5, QString::fromStdString(project.getResult()));
        if (!query.exec()) {
            return this->error(query);
        }
    }

    if (!query.prepare("INSERT INTO teams (id, project_id, name, leader_id) VALUES (?, ?, ?, ?)")) {
        return this->error(query);
    }
    for (const Team& team : system.getTeams()) {
        query.bindValue(0, team.getId());
        query.bindValue(1, team.getProjectId());
        query.bindValue(2, QString::fromStdString(team.getName()));
        if (team.getLeaderId() == 0) {
            query.bindValue(3, QVariant());
        }
        else {
            query.bindValue(3, team.getLeaderId());
        }
        if (!query.exec()) {
            return this->error(query);
        }
    }

    if (!query.prepare("INSERT INTO team_students (team_id, student_id) VALUES (?, ?)")) {
        return this->error(query);
    }
    for (const Team& team : system.getTeams()) {
        for (int id : team.getStudentIds()) {
            query.bindValue(0, team.getId());
            query.bindValue(1, id);
            if (!query.exec()) {
                return this->error(query);
            }
        }
    }

    if (!query.prepare("INSERT INTO tasks (id, project_id, name, description, deadline, status, type) VALUES (?, ?, ?, ?, ?, ?, ?)")) {
        return this->error(query);
    }
    for (const auto& task : system.getTasks()) {
        query.bindValue(0, task->getId());
        query.bindValue(1, task->getProjectId());
        query.bindValue(2, QString::fromStdString(task->getName()));
        query.bindValue(3, QString::fromStdString(task->getDescription()));
        query.bindValue(4, QString::fromStdString(task->getDeadline()));
        query.bindValue(5, QString::fromStdString(task->getStatus()));
        query.bindValue(6, QString::fromStdString(task->getType()));
        if (!query.exec()) {
            return this->error(query);
        }
    }

    if (!query.prepare("INSERT INTO task_students (task_id, student_id) VALUES (?, ?)")) {
        return this->error(query);
    }
    for (const auto& task : system.getTasks()) {
        for (int id : task->getStudentIds()) {
            query.bindValue(0, task->getId());
            query.bindValue(1, id);
            if (!query.exec()) {
                return this->error(query);
            }
        }
    }

    query.finish();
    if (!this->db.commit()) {
        std::cerr << this->db.lastError().text().toStdString() << '\n';
        this->db.rollback();
        return false;
    }
    return true;
}

bool DB::load(System& system) {
    if (!this->db.transaction()) {
        std::cerr << this->db.lastError().text().toStdString() << '\n';
        return false;
    }
    // use a temporary system to avoid losing current data
    System temp;
    QSqlQuery query(this->db);
    if (!query.exec("PRAGMA encoding") || !query.next()) {
        return this->error(query);
    }
    QString encoding = query.value(0).toString();
    query.finish();
    if (encoding != "UTF-8" && encoding != "UTF-16le" && encoding != "UTF-16be") {
        return this->error(query);
    }

    if (!query.exec("SELECT id, name, \"group\", CAST(name AS BLOB), CAST(\"group\" AS BLOB) FROM students ORDER BY id")) {
        return this->error(query);
    }
    while (query.next()) {
        if (!validText(query, 1, 2, "students", encoding)) {
            return this->error(query);
        }
        int id = readId(query.value(0));
        if (!temp.addStudent(Student(id, query.value(1).toString().toStdString(), query.value(2).toString().toStdString()))) {
            return this->error(query);
        }
    }
    if (query.lastError().isValid()) {
        return this->error(query);
    }

    if (!query.exec("SELECT id, name, description, deadline, status, result, CAST(name AS BLOB), CAST(description AS BLOB), CAST(deadline AS BLOB), CAST(status AS BLOB), CAST(result AS BLOB) FROM projects ORDER BY id")) {
        return this->error(query);
    }
    while (query.next()) {
        if (!validText(query, 1, 5, "projects", encoding)) {
            return this->error(query);
        }
        int id = readId(query.value(0));
        Project project(id, query.value(1).toString().toStdString(), query.value(2).toString().toStdString(), query.value(3).toString().toStdString());
        if (!project.setStatus(query.value(4).toString().toStdString())) {
            return this->error(query);
        }
        project.setResult(query.value(5).toString().toStdString());
        if (!temp.addProject(project)) {
            return this->error(query);
        }
    }
    if (query.lastError().isValid()) {
        return this->error(query);
    }

    if (!query.exec("SELECT id, project_id, name, CAST(name AS BLOB) FROM teams ORDER BY id")) {
        return this->error(query);
    }
    while (query.next()) {
        if (!validText(query, 2, 2, "teams", encoding)) {
            return this->error(query);
        }
        int id = readId(query.value(0));
        if (!temp.addTeam(Team(id, readId(query.value(1)), query.value(2).toString().toStdString()))) {
            return this->error(query);
        }
    }
    if (query.lastError().isValid()) {
        return this->error(query);
    }

    if (!query.exec("SELECT team_id, student_id FROM team_students ORDER BY team_id, student_id")) {
        return this->error(query);
    }
    while (query.next()) {
        int team_id = readId(query.value(0));
        int student_id = readId(query.value(1));
        const Team* team = temp.findTeam(team_id);
        if (team == nullptr || student_id == 0 || team->hasStudent(student_id)) {
            return this->error(query);
        }
        temp.addTeamStudent(team_id, student_id);
        if (!team->hasStudent(student_id)) {
            return this->error(query);
        }
    }
    if (query.lastError().isValid()) {
        return this->error(query);
    }

    // load leaders after team members
    if (!query.exec("SELECT id, leader_id FROM teams WHERE leader_id IS NOT NULL")) {
        return this->error(query);
    }
    while (query.next()) {
        int id = readId(query.value(0));
        int leader_id = readId(query.value(1));
        temp.setTeamLeader(id, leader_id);
        const Team* team = temp.findTeam(id);
        if (team == nullptr || leader_id <= 0 || team->getLeaderId() != leader_id) {
            return this->error(query);
        }
    }
    if (query.lastError().isValid()) {
        return this->error(query);
    }

    if (!query.exec("SELECT id, project_id, name, description, deadline, status, type, CAST(name AS BLOB), CAST(description AS BLOB), CAST(deadline AS BLOB), CAST(status AS BLOB), CAST(type AS BLOB) FROM tasks ORDER BY id")) {
        return this->error(query);
    }
    while (query.next()) {
        if (!validText(query, 2, 6, "tasks", encoding)) {
            return this->error(query);
        }
        int id = readId(query.value(0));
        int project_id = readId(query.value(1));
        std::string name = query.value(2).toString().toStdString();
        std::string description = query.value(3).toString().toStdString();
        std::string deadline = query.value(4).toString().toStdString();
        std::string status = query.value(5).toString().toStdString();
        std::string type = query.value(6).toString().toStdString();

        // create a task based on its stored type
        std::unique_ptr<Task> task;
        if (type == "individual") {
            task = std::make_unique<IndividualTask>(id, project_id, name, description, deadline, 0);
        }
        else if (type == "team") {
            task = std::make_unique<TeamTask>(id, project_id, name, description, deadline);
        }
        else {
            return this->error(query);
        }
        if (!task->setStatus(status)) {
            return this->error(query);
        }
        if (!temp.addTask(std::move(task))) {
            return this->error(query);
        }
    }
    if (query.lastError().isValid()) {
        return this->error(query);
    }

    if (!query.exec("SELECT task_id, student_id FROM task_students ORDER BY task_id, student_id")) {
        return this->error(query);
    }
    while (query.next()) {
        int task_id = readId(query.value(0));
        int student_id = readId(query.value(1));
        const Task* task = temp.findTask(task_id);
        if (task == nullptr || student_id == 0) {
            return this->error(query);
        }
        int count = task->getStudentCount();
        if (task->getType() == "individual" && count != 0) {
            return this->error(query);
        }
        temp.addTaskStudent(task_id, student_id);
        if (task->getStudentCount() != count + 1) {
            return this->error(query);
        }
    }
    if (query.lastError().isValid()) {
        return this->error(query);
    }

    if (!temp.valid()) {
        return this->error(query);
    }
    query.finish();
    if (!this->db.commit()) {
        std::cerr << this->db.lastError().text().toStdString() << '\n';
        this->db.rollback();
        return false;
    }
    system = std::move(temp);
    return true;
}
