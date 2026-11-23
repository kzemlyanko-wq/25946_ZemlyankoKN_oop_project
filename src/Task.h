#pragma once
#include <string>
#include <vector>

class Task {
    int id;
    int project_id;
    std::string name;
    std::string description;
    std::string deadline;
    std::string status;

public:
    Task(int id, int project_id, std::string name, std::string description, std::string deadline);
    virtual ~Task() = default;

    int getId() const;
    int getProjectId() const;
    std::string getName() const;
    std::string getDescription() const;
    std::string getDeadline() const;
    std::string getStatus() const;

    void setName(std::string name);
    void setDescription(std::string description);
    void setDeadline(std::string deadline);
    void setStatus(std::string status);

    virtual int getStudentCount() const = 0;
};

class IndividualTask : public Task {
    int student_id;

public:
    IndividualTask(int id, int project_id, std::string name, std::string description, std::string deadline, int student_id);

    int getStudentId() const;
    void setStudentId(int id);
    int getStudentCount() const override;
};

class TeamTask : public Task {
    std::vector<int> student_ids;

public:
    TeamTask(int id, int project_id, std::string name, std::string description, std::string deadline);

    const std::vector<int>& getStudentIds() const;
    void addStudent(int id);
    void removeStudent(int id);
    int getStudentCount() const override;
};
