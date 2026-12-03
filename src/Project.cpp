#include "Project.h"

Project::Project(int id, std::string name, std::string description, std::string deadline) :
    id(id),
    name(name),
    description(description),
    deadline(deadline),
    status("New")
{
}

int Project::getId() const {
    return this->id;
}

std::string Project::getName() const {
    return this->name;
}

std::string Project::getDescription() const {
    return this->description;
}

std::string Project::getDeadline() const {
    return this->deadline;
}

std::string Project::getStatus() const {
    return this->status;
}

std::string Project::getResult() const {
    return this->result;
}

void Project::setName(std::string name) {
    this->name = name;
}

void Project::setDescription(std::string description) {
    this->description = description;
}

void Project::setDeadline(std::string deadline) {
    this->deadline = deadline;
}

void Project::setStatus(std::string status) {
    this->status = status;
}

void Project::setResult(std::string result) {
    this->result = result;
}
