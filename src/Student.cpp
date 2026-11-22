#include "Student.h"

Student::Student(int id, std::string name, std::string group) :
    id(id),
    name(name),
    group(group)
{
}

int Student::getId() const {
    return this->id;
}

std::string Student::getName() const {
    return this->name;
}

std::string Student::getGroup() const {
    return this->group;
}

void Student::setName(std::string name) {
    this->name = name;
}

void Student::setGroup(std::string group) {
    this->group = group;
}
