#include "Team.h"
#include <algorithm>

Team::Team(int id, int project_id, std::string name) :
    id(id),
    project_id(project_id),
    name(name)
{
}

int Team::getId() const {
    return this->id;
}

int Team::getProjectId() const {
    return this->project_id;
}

std::string Team::getName() const {
    return this->name;
}

const std::vector<int>& Team::getStudentIds() const {
    return this->student_ids;
}

int Team::getLeaderId() const {
    return this->leader_id;
}

void Team::setName(std::string name) {
    this->name = name;
}

bool Team::hasStudent(int id) const {
    return std::find(student_ids.begin(), student_ids.end(), id) != student_ids.end();
}

void Team::addStudent(int id) {
    if (!hasStudent(id)) {
        student_ids.push_back(id);
    }
}

void Team::removeStudent(int id) {
    auto it = std::find(student_ids.begin(), student_ids.end(), id);

    if (it != student_ids.end()) {
        student_ids.erase(it);
    }

    if (leader_id == id) {
        leader_id = 0;
    }
}

void Team::setLeader(int id) {
    // 0 means no leader and only team members can be leaders
    if (id == 0 || hasStudent(id)) {
        leader_id = id;
    }
}
