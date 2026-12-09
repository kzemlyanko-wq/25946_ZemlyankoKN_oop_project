#include "Task.h"
#include <algorithm>

Task::Task(int id, int project_id, std::string name, std::string description, std::string deadline) :
    id(id),
    project_id(project_id),
    name(name),
    description(description),
    deadline(deadline),
    status("To do")
{
}

int Task::getId() const {
    return this->id;
}

int Task::getProjectId() const {
    return this->project_id;
}

std::string Task::getName() const {
    return this->name;
}

std::string Task::getDescription() const {
    return this->description;
}

std::string Task::getDeadline() const {
    return this->deadline;
}

std::string Task::getStatus() const {
    return this->status;
}

void Task::setName(std::string name) {
    this->name = name;
}

void Task::setDescription(std::string description) {
    this->description = description;
}

void Task::setDeadline(std::string deadline) {
    this->deadline = deadline;
}

bool Task::setStatus(std::string status) {
    if (status == "To do" || status == "In progress" || status == "Done") {
        this->status = status;
        return true;
    }
    return false;
}

IndividualTask::IndividualTask(int id, int project_id, std::string name, std::string description, std::string deadline, int student_id) :
    Task(id, project_id, name, description, deadline),
    student_id(student_id)
{
}

int IndividualTask::getStudentId() const {
    return this->student_id;
}

void IndividualTask::setStudentId(int id) {
    this->student_id = id;
}

std::string IndividualTask::getType() const {
    return "individual";
}

int IndividualTask::getStudentCount() const {
    return this->student_id == 0 ? 0 : 1;
}

std::vector<int> IndividualTask::getStudentIds() const {
    // empty list if no student is assigned
    if (this->student_id == 0) {
        return {};
    }
    return {this->student_id};
}

void IndividualTask::addStudent(int id) {
    // replace the previous assignee
    this->setStudentId(id);
}

void IndividualTask::removeStudent(int id) {
    if (this->student_id == id) {
        this->student_id = 0;
    }
}

TeamTask::TeamTask(int id, int project_id, std::string name, std::string description, std::string deadline) :
    Task(id, project_id, name, description, deadline)
{
}

std::vector<int> TeamTask::getStudentIds() const {
    return this->student_ids;
}

void TeamTask::addStudent(int id) {
    if (std::find(student_ids.begin(), student_ids.end(), id) == student_ids.end()) {
        student_ids.push_back(id);
    }
}

void TeamTask::removeStudent(int id) {
    auto it = std::find(student_ids.begin(), student_ids.end(), id);

    if (it != student_ids.end()) {
        student_ids.erase(it);
    }
}

std::string TeamTask::getType() const {
    return "team";
}

int TeamTask::getStudentCount() const {
    return static_cast<int>(this->student_ids.size());
}
