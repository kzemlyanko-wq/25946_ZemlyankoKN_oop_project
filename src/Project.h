#pragma once
#include <string>

class Project {
    int id;
    std::string name;
    std::string description;
    std::string deadline;
    std::string status;
    std::string result;

public:
    Project(int id, std::string name, std::string description, std::string deadline);

    int getId() const;
    std::string getName() const;
    std::string getDescription() const;
    std::string getDeadline() const;
    std::string getStatus() const;
    std::string getResult() const;

    void setName(std::string name);
    void setDescription(std::string description);
    void setDeadline(std::string deadline);
    void setStatus(std::string status);
    void setResult(std::string result);
};
