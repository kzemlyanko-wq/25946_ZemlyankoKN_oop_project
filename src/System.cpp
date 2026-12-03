#include "System.h"
#include <utility>

static bool projectStatus(std::string status) {
    return status == "New" || status == "In progress" || status == "Done";
}

static bool taskStatus(std::string status) {
    return status == "To do" || status == "In progress" || status == "Done";
}

static bool taskType(const Task& task) {
    return (task.getType() == "individual" && task.getStudentIds().size() <= 1) || task.getType() == "team";
}

bool System::addStudent(Student student) {
    if (student.getId() > 0 && findStudent(student.getId()) == nullptr) {
        this->students.push_back(student);
        return true;
    }
    return false;
}

const Student* System::findStudent(int id) const {
    for (const Student& student : this->students) {
        if (student.getId() == id) {
            return &student;
        }
    }
    return nullptr;
}

Student* System::editStudent(int id) {
    for (Student& student : this->students) {
        if (student.getId() == id) {
            return &student;
        }
    }
    return nullptr;
}

void System::removeStudent(int id) {
    for (std::size_t i = 0; i < this->students.size(); i++) {
        if (this->students[i].getId() == id) {
            for (Team& team : this->teams) {
                team.removeStudent(id);
            }
            for (const auto& task : this->tasks) {
                task->removeStudent(id);
            }
            this->students.erase(this->students.begin() + i);
            return;
        }
    }
}

bool System::addTeam(Team team) {
    if (team.getId() <= 0 || findTeam(team.getId()) != nullptr || findProject(team.getProjectId()) == nullptr) {
        return false;
    }
    for (int id : team.getStudentIds()) {
        if (findStudent(id) == nullptr) {
            return false;
        }
    }
    if (team.getLeaderId() != 0 && !team.hasStudent(team.getLeaderId())) {
        return false;
    }
    this->teams.push_back(team);
    return true;
}

const Team* System::findTeam(int id) const {
    for (const Team& team : this->teams) {
        if (team.getId() == id) {
            return &team;
        }
    }
    return nullptr;
}

Team* System::editTeam(int id) {
    for (Team& team : this->teams) {
        if (team.getId() == id) {
            return &team;
        }
    }
    return nullptr;
}

void System::removeTeam(int id) {
    for (std::size_t i = 0; i < this->teams.size(); i++) {
        if (this->teams[i].getId() == id) {
            int project_id = this->teams[i].getProjectId();
            std::vector<int> ids = this->teams[i].getStudentIds();
            this->teams.erase(this->teams.begin() + i);
            for (int student_id : ids) {
                this->removeProjectStudent(project_id, student_id);
            }
            return;
        }
    }
}

bool System::addProject(Project project) {
    if (project.getId() > 0 && findProject(project.getId()) == nullptr && projectStatus(project.getStatus())) {
        this->projects.push_back(project);
        return true;
    }
    return false;
}

const Project* System::findProject(int id) const {
    for (const Project& project : this->projects) {
        if (project.getId() == id) {
            return &project;
        }
    }
    return nullptr;
}

Project* System::editProject(int id) {
    for (Project& project : this->projects) {
        if (project.getId() == id) {
            return &project;
        }
    }
    return nullptr;
}

void System::removeProject(int id) {
    for (std::size_t i = 0; i < this->projects.size(); i++) {
        if (this->projects[i].getId() == id) {
            for (auto it = this->tasks.begin(); it != this->tasks.end();) {
                if ((*it)->getProjectId() == id) {
                    it = this->tasks.erase(it);
                }
                else {
                    it++;
                }
            }
            for (auto it = this->teams.begin(); it != this->teams.end();) {
                if (it->getProjectId() == id) {
                    it = this->teams.erase(it);
                }
                else {
                    it++;
                }
            }
            this->projects.erase(this->projects.begin() + i);
            return;
        }
    }
}

bool System::addTask(std::unique_ptr<Task> task) {
    if (task == nullptr || task->getId() <= 0 || findTask(task->getId()) != nullptr || findProject(task->getProjectId()) == nullptr || !taskStatus(task->getStatus()) || !taskType(*task)) {
        return false;
    }
    for (int id : task->getStudentIds()) {
        if (findStudent(id) == nullptr || !hasProjectStudent(task->getProjectId(), id)) {
            return false;
        }
    }
    this->tasks.push_back(std::move(task));
    return true;
}

const Task* System::findTask(int id) const {
    for (const auto& task : this->tasks) {
        if (task != nullptr && task->getId() == id) {
            return task.get();
        }
    }
    return nullptr;
}

Task* System::editTask(int id) {
    for (std::unique_ptr<Task>& task : this->tasks) {
        if (task != nullptr && task->getId() == id) {
            return task.get();
        }
    }
    return nullptr;
}

void System::removeTask(int id) {
    for (std::size_t i = 0; i < this->tasks.size(); i++) {
        if (this->tasks[i]->getId() == id) {
            this->tasks.erase(this->tasks.begin() + i);
            return;
        }
    }
}

const std::vector<Student>& System::getStudents() const {
    return this->students;
}

const std::vector<Team>& System::getTeams() const {
    return this->teams;
}

const std::vector<Project>& System::getProjects() const {
    return this->projects;
}

std::vector<const Task*> System::getTasks() const {
    std::vector<const Task*> tasks;
    for (const auto& task : this->tasks) {
        tasks.push_back(task.get());
    }
    return tasks;
}

bool System::hasProjectStudent(int project_id, int student_id) const {
    for (const Team& team : this->teams) {
        if (team.getProjectId() == project_id && team.hasStudent(student_id)) {
            return true;
        }
    }
    return false;
}

void System::removeProjectStudent(int project_id, int student_id) {
    if (!hasProjectStudent(project_id, student_id)) {
        for (const auto& task : this->tasks) {
            if (task->getProjectId() == project_id) {
                task->removeStudent(student_id);
            }
        }
    }
}

void System::addTeamStudent(int team_id, int student_id) {
    Team* team = editTeam(team_id);
    if (team != nullptr && findStudent(student_id) != nullptr) {
        team->addStudent(student_id);
    }
}

void System::removeTeamStudent(int team_id, int student_id) {
    Team* team = editTeam(team_id);
    if (team != nullptr) {
        team->removeStudent(student_id);
        this->removeProjectStudent(team->getProjectId(), student_id);
    }
}

void System::setTeamLeader(int team_id, int student_id) {
    Team* team = editTeam(team_id);
    if (team != nullptr && findStudent(student_id) != nullptr) {
        team->setLeader(student_id);
    }
}

void System::addTaskStudent(int task_id, int student_id) {
    Task* task = editTask(task_id);
    if (task != nullptr && findStudent(student_id) != nullptr && hasProjectStudent(task->getProjectId(), student_id)) {
        task->addStudent(student_id);
    }
}

void System::removeTaskStudent(int task_id, int student_id) {
    Task* task = editTask(task_id);
    if (task != nullptr) {
        task->removeStudent(student_id);
    }
}

void System::setTaskStatus(int id, std::string status) {
    Task* task = editTask(id);
    if (task != nullptr && taskStatus(status)) {
        task->setStatus(status);
    }
}

void System::setProjectStatus(int id, std::string status) {
    Project* project = editProject(id);
    if (project != nullptr && projectStatus(status)) {
        project->setStatus(status);
    }
}

void System::setProjectResult(int id, std::string result) {
    Project* project = editProject(id);
    if (project != nullptr) {
        project->setResult(result);
    }
}

double System::getProgress(int project_id) const {
    int count = 0;
    int done = 0;
    for (const auto& task : this->tasks) {
        if (task->getProjectId() == project_id) {
            count++;
            if (task->getStatus() == "Done") {
                done++;
            }
        }
    }
    if (count == 0) {
        return 0;
    }
    return 100.0 * done / count;
}

void System::updateStudent(int id, std::string name, std::string group) {
    Student* student = editStudent(id);
    if (student != nullptr) {
        student->setName(name);
        student->setGroup(group);
    }
}

void System::updateTeam(int id, std::string name) {
    Team* team = editTeam(id);
    if (team != nullptr) {
        team->setName(name);
    }
}

void System::updateProject(int id, std::string name, std::string description, std::string deadline) {
    Project* project = editProject(id);
    if (project != nullptr) {
        project->setName(name);
        project->setDescription(description);
        project->setDeadline(deadline);
    }
}

void System::updateTask(int id, std::string name, std::string description, std::string deadline) {
    Task* task = editTask(id);
    if (task != nullptr) {
        task->setName(name);
        task->setDescription(description);
        task->setDeadline(deadline);
    }
}

bool System::valid() const {
    for (const Student& student : this->students) {
        if (student.getId() <= 0 || findStudent(student.getId()) != &student) {
            return false;
        }
    }
    for (const Project& project : this->projects) {
        if (project.getId() <= 0 || findProject(project.getId()) != &project || !projectStatus(project.getStatus())) {
            return false;
        }
    }
    for (const Team& team : this->teams) {
        if (team.getId() <= 0 || findTeam(team.getId()) != &team || findProject(team.getProjectId()) == nullptr) {
            return false;
        }
        if (team.getLeaderId() != 0 && !team.hasStudent(team.getLeaderId())) {
            return false;
        }
        for (int id : team.getStudentIds()) {
            if (findStudent(id) == nullptr) {
                return false;
            }
        }
    }
    for (const auto& task : this->tasks) {
        if (task == nullptr || task->getId() <= 0 || findTask(task->getId()) != task.get() || findProject(task->getProjectId()) == nullptr || !taskStatus(task->getStatus()) || !taskType(*task)) {
            return false;
        }
        for (int id : task->getStudentIds()) {
            if (findStudent(id) == nullptr || !hasProjectStudent(task->getProjectId(), id)) {
                return false;
            }
        }
    }
    return true;
}
