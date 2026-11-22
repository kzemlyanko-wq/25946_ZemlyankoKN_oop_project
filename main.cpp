#include "src/Student.h"
#include "src/Team.h"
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
    return 0;
}
