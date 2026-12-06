#include <gtest/gtest.h>
#include "DB.h"
#include <QCoreApplication>
#include <QTemporaryDir>
#include <QSqlQuery>
#include <QVariant>
#include <memory>
#include <utility>
#include <limits>

class DBTest : public testing::Test {
protected:
    QTemporaryDir directory;
    QString path;
    std::unique_ptr<DB> db;

    void SetUp() override {
        ASSERT_TRUE(directory.isValid());
        path = directory.filePath("projects.db");
        db = std::make_unique<DB>();
        ASSERT_TRUE(db->open(path));
        ASSERT_TRUE(db->createTables());
    }

    void close() {
        db.reset();
        if (QSqlDatabase::contains()) {
            QString name = QSqlDatabase::database().connectionName();
            QSqlDatabase::database().close();
            QSqlDatabase::removeDatabase(name);
        }
    }

    void TearDown() override {
        close();
    }
};

static System makeSystem() {
    System system;
    system.addStudent(Student(1, "Студент 'Один'", "25946"));
    system.addStudent(Student(2, "Student Two", "25947"));
    system.addStudent(Student(3, "Student Three", "25948"));
    system.addProject(Project(10, "Project", "Описание\nСтрока", "2026-12-15"));
    system.setProjectStatus(10, "In progress");
    system.setProjectResult(10, "Результат\n\"Текст\"\t\\ 😀");
    system.addTeam(Team(1, 10, "Команда"));
    system.addTeamStudent(1, 1);
    system.addTeamStudent(1, 2);
    system.setTeamLeader(1, 1);
    system.addTeam(Team(2, 10, "Empty team"));
    system.addTask(std::make_unique<IndividualTask>(1, 10, "Individual", "Description", "2026-12-10", 1));
    system.addTask(std::make_unique<TeamTask>(2, 10, "Team task", "", "2026-12-15"));
    system.addTaskStudent(2, 1);
    system.addTaskStudent(2, 2);
    system.setTaskStatus(1, "Done");
    system.setTaskStatus(2, "In progress");
    system.addTask(std::make_unique<IndividualTask>(3, 10, "Unassigned", "", "2026-12-15", 0));
    system.addTask(std::make_unique<TeamTask>(4, 10, "Empty task", "", "2026-12-15"));
    return system;
}

static void expectSame(const System& original, const System& loaded) {
    ASSERT_EQ(original.getStudents().size(), loaded.getStudents().size());
    ASSERT_EQ(original.getProjects().size(), loaded.getProjects().size());
    ASSERT_EQ(original.getTeams().size(), loaded.getTeams().size());
    ASSERT_EQ(original.getTasks().size(), loaded.getTasks().size());
    for (const Student& student : original.getStudents()) {
        const Student* other = loaded.findStudent(student.getId());
        ASSERT_NE(other, nullptr);
        EXPECT_EQ(student.getName(), other->getName());
        EXPECT_EQ(student.getGroup(), other->getGroup());
    }
    for (const Project& project : original.getProjects()) {
        const Project* other = loaded.findProject(project.getId());
        ASSERT_NE(other, nullptr);
        EXPECT_EQ(project.getName(), other->getName());
        EXPECT_EQ(project.getDescription(), other->getDescription());
        EXPECT_EQ(project.getDeadline(), other->getDeadline());
        EXPECT_EQ(project.getStatus(), other->getStatus());
        EXPECT_EQ(project.getResult(), other->getResult());
        EXPECT_DOUBLE_EQ(original.getProgress(project.getId()), loaded.getProgress(project.getId()));
    }
    for (const Team& team : original.getTeams()) {
        const Team* other = loaded.findTeam(team.getId());
        ASSERT_NE(other, nullptr);
        EXPECT_EQ(team.getProjectId(), other->getProjectId());
        EXPECT_EQ(team.getName(), other->getName());
        EXPECT_EQ(team.getStudentIds(), other->getStudentIds());
        EXPECT_EQ(team.getLeaderId(), other->getLeaderId());
    }
    for (const Task* task : original.getTasks()) {
        const Task* other = loaded.findTask(task->getId());
        ASSERT_NE(other, nullptr);
        EXPECT_EQ(task->getProjectId(), other->getProjectId());
        EXPECT_EQ(task->getName(), other->getName());
        EXPECT_EQ(task->getDescription(), other->getDescription());
        EXPECT_EQ(task->getDeadline(), other->getDeadline());
        EXPECT_EQ(task->getStatus(), other->getStatus());
        EXPECT_EQ(task->getType(), other->getType());
        EXPECT_EQ(task->getStudentCount(), other->getStudentCount());
        EXPECT_EQ(task->getStudentIds(), other->getStudentIds());
    }
    EXPECT_TRUE(loaded.valid());
}

TEST_F(DBTest, TablesAndForeignKeys) {
    QSqlQuery query;
    ASSERT_TRUE(query.exec("PRAGMA foreign_keys"));
    ASSERT_TRUE(query.next());
    EXPECT_EQ(query.value(0).toInt(), 1);
    query.finish();
    ASSERT_TRUE(query.exec("SELECT COUNT(*) FROM sqlite_master WHERE type = 'table' AND name IN ('students', 'projects', 'teams', 'team_students', 'tasks', 'task_students')"));
    ASSERT_TRUE(query.next());
    EXPECT_EQ(query.value(0).toInt(), 6);
    query.finish();
    EXPECT_FALSE(query.exec("INSERT INTO teams (id, project_id, name) VALUES (1, 99, 'Invalid')"));
}

TEST_F(DBTest, EmptySystem) {
    System system;
    ASSERT_TRUE(db->save(system));
    System loaded = makeSystem();
    ASSERT_TRUE(db->load(loaded));
    expectSame(system, loaded);
}

TEST_F(DBTest, SaveAndLoad) {
    System original = makeSystem();
    ASSERT_TRUE(db->save(original));
    System loaded;
    ASSERT_TRUE(db->load(loaded));
    expectSame(original, loaded);
    EXPECT_NE(dynamic_cast<const IndividualTask*>(loaded.findTask(1)), nullptr);
    EXPECT_NE(dynamic_cast<const TeamTask*>(loaded.findTask(2)), nullptr);
    EXPECT_NE(dynamic_cast<const IndividualTask*>(loaded.findTask(3)), nullptr);
    EXPECT_NE(dynamic_cast<const TeamTask*>(loaded.findTask(4)), nullptr);
    ASSERT_NE(loaded.findTask(3), nullptr);
    ASSERT_NE(loaded.findTask(4), nullptr);
    EXPECT_EQ(loaded.findTask(3)->getStudentCount(), 0);
    EXPECT_EQ(loaded.findTask(4)->getStudentCount(), 0);
}

TEST_F(DBTest, ReopenDatabase) {
    System original = makeSystem();
    ASSERT_TRUE(db->save(original));
    close();
    db = std::make_unique<DB>();
    ASSERT_TRUE(db->open(path));
    ASSERT_TRUE(db->createTables());
    System loaded;
    ASSERT_TRUE(db->load(loaded));
    expectSame(original, loaded);
}

TEST_F(DBTest, RepeatedSaveAndLoad) {
    System original = makeSystem();
    ASSERT_TRUE(db->save(original));
    ASSERT_TRUE(db->save(original));
    System loaded;
    ASSERT_TRUE(db->load(loaded));
    ASSERT_TRUE(db->load(loaded));
    expectSame(original, loaded);
}

TEST_F(DBTest, UpdateAndDelete) {
    System original = makeSystem();
    ASSERT_TRUE(db->save(original));
    original.updateStudent(2, "New name", "New group");
    original.removeStudent(1);
    original.removeTask(4);
    original.setProjectResult(10, "New result");
    ASSERT_TRUE(db->save(original));
    System loaded;
    ASSERT_TRUE(db->load(loaded));
    expectSame(original, loaded);
    EXPECT_EQ(loaded.findStudent(1), nullptr);
    EXPECT_EQ(loaded.findTask(4), nullptr);
    original.removeProject(10);
    ASSERT_TRUE(db->save(original));
    ASSERT_TRUE(db->load(loaded));
    expectSame(original, loaded);
    System empty;
    ASSERT_TRUE(db->save(empty));
    ASSERT_TRUE(db->load(loaded));
    expectSame(empty, loaded);
}

TEST_F(DBTest, RollbackOnSaveError) {
    System original = makeSystem();
    ASSERT_TRUE(db->save(original));
    QSqlQuery query;
    ASSERT_TRUE(query.exec("CREATE TRIGGER reject_assignment BEFORE INSERT ON task_students BEGIN SELECT RAISE(ABORT, 'Test error'); END"));
    System changed = makeSystem();
    changed.updateStudent(1, "Changed", "25949");
    EXPECT_FALSE(db->save(changed));
    System loaded;
    ASSERT_TRUE(db->load(loaded));
    expectSame(original, loaded);
    ASSERT_TRUE(query.exec("DROP TRIGGER reject_assignment"));
    ASSERT_TRUE(db->save(changed));
    ASSERT_TRUE(db->load(loaded));
    expectSame(changed, loaded);
}

TEST_F(DBTest, RejectInvalidSystem) {
    System original = makeSystem();
    ASSERT_TRUE(db->save(original));
    System invalid = makeSystem();
    auto task = std::make_unique<TeamTask>(5, 10, "Task", "", "");
    Task* pointer = task.get();
    ASSERT_TRUE(invalid.addTask(std::move(task)));
    pointer->addStudent(99);
    EXPECT_FALSE(db->save(invalid));
    System loaded;
    ASSERT_TRUE(db->load(loaded));
    expectSame(original, loaded);
}

TEST_F(DBTest, RejectInvalidRelations) {
    System original = makeSystem();
    System loaded = makeSystem();
    QSqlQuery query;
    const char* invalid[] = {
        "UPDATE teams SET leader_id = 3 WHERE id = 1",
        "INSERT INTO task_students VALUES (2, 3)",
        "INSERT INTO task_students VALUES (1, 2)"
    };
    for (const char* sql : invalid) {
        SCOPED_TRACE(sql);
        ASSERT_TRUE(db->save(original));
        ASSERT_TRUE(query.exec(sql));
        EXPECT_FALSE(db->load(loaded));
        expectSame(original, loaded);
    }
}

TEST_F(DBTest, RejectInvalidText) {
    System original = makeSystem();
    System loaded = makeSystem();
    const char* invalid[] = {
        "UPDATE students SET name = CAST(x'FF' AS TEXT) WHERE id = 1",
        "UPDATE students SET \"group\" = x'FF' WHERE id = 1",
        "UPDATE projects SET result = CAST(x'C080' AS TEXT) WHERE id = 10",
        "UPDATE teams SET name = CAST(x'EDA080' AS TEXT) WHERE id = 1",
        "UPDATE tasks SET description = CAST(x'E282' AS TEXT) WHERE id = 1"
    };
    QSqlQuery query;
    for (const char* sql : invalid) {
        SCOPED_TRACE(sql);
        ASSERT_TRUE(db->save(original));
        ASSERT_TRUE(query.exec(sql));
        const Task* task = loaded.findTask(1);
        EXPECT_FALSE(db->load(loaded));
        EXPECT_EQ(loaded.findTask(1), task);
        expectSame(original, loaded);
    }
    ASSERT_TRUE(query.exec("SELECT hex(description) FROM tasks WHERE id = 1"));
    ASSERT_TRUE(query.next());
    EXPECT_EQ(query.value(0).toString().toStdString(), "E282");
}

TEST_F(DBTest, RejectNullFromOldSchema) {
    System original = makeSystem();
    System loaded = makeSystem();
    QSqlQuery query;
    ASSERT_TRUE(query.exec("DROP TABLE students"));
    ASSERT_TRUE(query.exec("CREATE TABLE students (id INTEGER PRIMARY KEY, name TEXT, \"group\" TEXT)"));
    ASSERT_TRUE(query.exec("INSERT INTO students VALUES (1, NULL, '25946')"));
    EXPECT_FALSE(db->load(loaded));
    expectSame(original, loaded);
}

TEST_F(DBTest, IdRange) {
    System original;
    ASSERT_TRUE(original.addStudent(Student(std::numeric_limits<int>::max(), "Max", "")));
    ASSERT_TRUE(db->save(original));
    QSqlQuery query;
    EXPECT_FALSE(query.exec("INSERT INTO students VALUES (2147483648, 'Invalid', '')"));
    System loaded;
    ASSERT_TRUE(db->load(loaded));
    expectSame(original, loaded);
    ASSERT_TRUE(query.exec("DROP TABLE students"));
    ASSERT_TRUE(query.exec("CREATE TABLE students (id INTEGER, name TEXT, \"group\" TEXT)"));
    ASSERT_TRUE(query.exec("INSERT INTO students VALUES (4294967298, 'Invalid', '')"));
    EXPECT_FALSE(db->load(loaded));
    expectSame(original, loaded);
}

TEST_F(DBTest, RejectInvalidStatusAndType) {
    System original = makeSystem();
    System loaded = makeSystem();
    QSqlQuery query;
    ASSERT_TRUE(query.exec("PRAGMA ignore_check_constraints = ON"));
    const char* invalid[] = {
        "UPDATE projects SET status = 'Invalid' WHERE id = 10",
        "UPDATE tasks SET status = 'Invalid' WHERE id = 1",
        "UPDATE tasks SET type = 'Invalid' WHERE id = 1"
    };
    for (const char* sql : invalid) {
        SCOPED_TRACE(sql);
        ASSERT_TRUE(db->save(original));
        ASSERT_TRUE(query.exec(sql));
        EXPECT_FALSE(db->load(loaded));
        expectSame(original, loaded);
    }
}

int main(int argc, char* argv[]) {
    QCoreApplication app(argc, argv);
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
