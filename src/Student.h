#pragma once
#include <string>

class Student {
    int id;
    std::string name;
    std::string group;

public:
    Student(int id, std::string name, std::string group);

    int getId() const;
    std::string getName() const;
    std::string getGroup() const;

    void setName(std::string name);
    void setGroup(std::string group);
};
