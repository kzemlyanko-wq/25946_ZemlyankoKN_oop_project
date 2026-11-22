#pragma once
#include <string>
#include <vector>

class Team {
    int id;
    int project_id;
    std::string name;
    std::vector<int> student_ids;
    int leader_id = 0;

public:
    Team(int id, int project_id, std::string name);

    int getId() const;
    int getProjectId() const;
    std::string getName() const;
    const std::vector<int>& getStudentIds() const;
    int getLeaderId() const;

    void setName(std::string name);
    bool hasStudent(int id) const;
    void addStudent(int id);
    void removeStudent(int id);
    void setLeader(int id);
};
