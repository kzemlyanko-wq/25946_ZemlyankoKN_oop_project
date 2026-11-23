#include "src/Student.h"
#include "src/Team.h"
#include "src/Project.h"
#include "src/Task.h"
#include <iostream>

int main() {
    Student s1(1, "Kirill Zemlyanko", "25946");
    Student s2(2, "Roman Podkopaev", "25946");

    Team t(1, 10, "Ultramind");
    t.addStudent(s1.getId());
    t.addStudent(s2.getId());
    t.setLeader(s1.getId());

    std::cout << "Team: " << t.getName() << '\n';
    std::cout << "Students: " << t.getStudentIds().size() << '\n';
    std::cout << "Leader ID: " << t.getLeaderId() << '\n';

    Project p(10, "Student Project Management", "OOP course project", "2026-12-15");
    IndividualTask task1(1, p.getId(), "Write code", "Create classes", "2026-12-01", s1.getId());
    TeamTask task2(2, p.getId(), "Prepare report", "Course report", "2026-12-10");
    task2.addStudent(s1.getId());
    task2.addStudent(s2.getId());
    task1.setStatus("Done");

    Task* tasks[] = {&task1, &task2};

    std::cout << "Project: " << p.getName() << '\n';
    for (Task* task : tasks) {
        std::cout << task->getName() << " | " << task->getStatus() << " | Students: " << task->getStudentCount() << '\n';
    }

    return 0;
}
