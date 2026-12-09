#pragma once
#include "Student.h"
#include "Team.h"
#include "Project.h"
#include "Task.h"
#include <vector>
#include <memory>

class System {
    std::vector<Student> students;
    std::vector<Team> teams;
    std::vector<Project> projects;
    // store both task types using base class pointers
    std::vector<std::unique_ptr<Task>> tasks;

    Student* editStudent(int id);
    Team* editTeam(int id);
    Project* editProject(int id);
    Task* editTask(int id);
    bool hasProjectStudent(int project_id, int student_id) const;
    void removeProjectStudent(int project_id, int student_id);

public:
    bool addStudent(Student student);
    const Student* findStudent(int id) const;
    void removeStudent(int id);

    bool addTeam(Team team);
    const Team* findTeam(int id) const;
    void removeTeam(int id);

    bool addProject(Project project);
    const Project* findProject(int id) const;
    void removeProject(int id);

    bool addTask(std::unique_ptr<Task> task);
    const Task* findTask(int id) const;
    void removeTask(int id);

    const std::vector<Student>& getStudents() const;
    const std::vector<Team>& getTeams() const;
    const std::vector<Project>& getProjects() const;
    std::vector<const Task*> getTasks() const;

    void addTeamStudent(int team_id, int student_id);
    void removeTeamStudent(int team_id, int student_id);
    void setTeamLeader(int team_id, int student_id);
    void addTaskStudent(int task_id, int student_id);
    void removeTaskStudent(int task_id, int student_id);
    void updateStudent(int id, std::string name, std::string group);
    void updateTeam(int id, std::string name);
    void updateProject(int id, std::string name, std::string description, std::string deadline);
    void updateTask(int id, std::string name, std::string description, std::string deadline);
    void setTaskStatus(int id, std::string status);
    void setProjectStatus(int id, std::string status);
    void setProjectResult(int id, std::string result);
    bool valid() const;
    int getTaskCount(int project_id, bool done_only = false) const;
    double getProgress(int project_id) const;
};
