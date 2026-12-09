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
    // safe deletion through a base class pointer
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
    bool setStatus(std::string status);

    virtual std::string getType() const = 0;
    virtual int getStudentCount() const = 0;
    virtual std::vector<int> getStudentIds() const = 0;
    virtual void addStudent(int id) = 0;
    virtual void removeStudent(int id) = 0;
};

class IndividualTask : public Task {
    int student_id;

public:
    IndividualTask(int id, int project_id, std::string name, std::string description, std::string deadline, int student_id);

    int getStudentId() const;
    void setStudentId(int id);
    std::string getType() const override;
    int getStudentCount() const override;
    std::vector<int> getStudentIds() const override;
    void addStudent(int id) override;
    void removeStudent(int id) override;
};

class TeamTask : public Task {
    std::vector<int> student_ids;

public:
    TeamTask(int id, int project_id, std::string name, std::string description, std::string deadline);

    std::vector<int> getStudentIds() const override;
    void addStudent(int id) override;
    void removeStudent(int id) override;
    std::string getType() const override;
    int getStudentCount() const override;
};
