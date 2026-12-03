#include "src/System.h"
#include "src/DB.h"
#include <QCoreApplication>
#include <iostream>
#include <memory>

int main(int argc, char* argv[]) {
    QCoreApplication app(argc, argv);
    DB db;
    if (!db.open() || !db.createTables()) {
        return 1;
    }
    std::cout << "Database ready\n";

    System system;
    if (!db.load(system)) {
        return 1;
    }
    std::cout << "Data loaded\n";

    if (argc > 1 && std::string(argv[1]) == "--demo") {
        if (!system.getStudents().empty() || !system.getProjects().empty() || !system.getTeams().empty() || !system.getTasks().empty()) {
            std::cout << "Database is not empty\n";
        }
        else {
            Student s1(1, "Kirill Zemlyanko", "25946");
            Student s2(2, "Roman Podkopaev", "25946");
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

            if (!db.save(system)) {
                return 1;
            }
            std::cout << "Data saved\n";
        }
    }

    std::cout << "Students: " << system.getStudents().size() << '\n';
    for (const Student& student : system.getStudents()) {
        std::cout << student.getId() << " | " << student.getName() << " | " << student.getGroup() << '\n';
    }
    for (const Team& team : system.getTeams()) {
        std::cout << "Team: " << team.getName() << " | Students: " << team.getStudentIds().size() << " | Leader ID: " << team.getLeaderId() << '\n';
    }
    for (const Project& project : system.getProjects()) {
        std::cout << "Project: " << project.getName() << " | Progress: " << system.getProgress(project.getId()) << "%\n";
        std::cout << "Result: " << project.getResult() << '\n';
    }
    for (const auto& task : system.getTasks()) {
        std::cout << task->getName() << " | " << task->getType() << " | " << task->getStatus() << " | Students: " << task->getStudentCount() << '\n';
    }

    return 0;
}
