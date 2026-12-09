#include "src/MainWindow.h"
#include "src/DB.h"
#include <QApplication>
#include <QCommandLineParser>
#include <QCommandLineOption>
#include <QDir>
#include <QFileInfo>
#include <QStandardPaths>
#include <QMessageBox>
#include <memory>

static void fillDemo(System& system) {
    Student s1(1, "Student One", "25946");
    Student s2(2, "Student Two", "25946");
    system.addStudent(s1);
    system.addStudent(s2);

    Project p(10, "Student Project Management", "OOP course project", "2026-12-15");
    system.addProject(p);

    Team t(1, p.getId(), "Ultramind");
    system.addTeam(t);
    system.addTeamStudent(t.getId(), s1.getId());
    system.addTeamStudent(t.getId(), s2.getId());
    system.setTeamLeader(t.getId(), s1.getId());

    system.addTask(std::make_unique<IndividualTask>(1, p.getId(), "Write code", "Create classes", "2026-12-01", s1.getId()));
    system.addTask(std::make_unique<TeamTask>(2, p.getId(), "Prepare report", "Course report", "2026-12-10"));
    system.addTaskStudent(2, s1.getId());
    system.addTaskStudent(2, s2.getId());
    system.setTaskStatus(1, "Done");
    system.setTaskStatus(2, "Done");
    system.setProjectStatus(p.getId(), "Done");
    system.setProjectResult(p.getId(), "Code and report completed");
}

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("StudentProjects");

    QCommandLineParser parser;
    parser.addHelpOption();
    QCommandLineOption demo("demo", "Fill an empty database with demo data.");
    QCommandLineOption database("database", "Use a specific database file.", "path");
    parser.addOption(demo);
    parser.addOption(database);
    parser.process(app);

    QString path;
    if (parser.isSet(database)) {
        path = QFileInfo(parser.value(database)).absoluteFilePath();
    }
    else {
        // store the database in the local app data folder
        QString folder = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);
        if (folder.isEmpty() || !QDir().mkpath(folder)) {
            QMessageBox::critical(nullptr, QStringLiteral("Ошибка"), QStringLiteral("Не удалось создать каталог базы данных."));
            return 1;
        }
        path = QDir(folder).filePath("projects.db");
    }

    DB db;
    if (!db.open(path) || !db.createTables()) {
        QMessageBox::critical(nullptr, QStringLiteral("Ошибка"), QStringLiteral("Не удалось открыть базу данных:\n") + path);
        return 1;
    }
    System system;
    if (!db.load(system)) {
        QMessageBox::critical(nullptr, QStringLiteral("Ошибка"), QStringLiteral("Не удалось загрузить базу данных:\n") + path);
        return 1;
    }

    // add demo data only to an empty system
    if (parser.isSet(demo) && system.getStudents().empty() && system.getProjects().empty() && system.getTeams().empty() && system.getTasks().empty()) {
        fillDemo(system);
        if (!db.save(system)) {
            QMessageBox::critical(nullptr, QStringLiteral("Ошибка"), QStringLiteral("Не удалось сохранить демонстрационные данные."));
            return 1;
        }
    }

    MainWindow window(system, db);
    window.show();
    return app.exec();
}
