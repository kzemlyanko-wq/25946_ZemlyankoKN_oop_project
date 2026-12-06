#include <gtest/gtest.h>
#include "System.h"
#include <limits>

static System makeSystem() {
    System system;
    system.addStudent(Student(1, "One", "25946"));
    system.addStudent(Student(2, "Two", "25946"));
    system.addStudent(Student(3, "Three", "25947"));
    system.addProject(Project(10, "Project", "Description", "2026-12-15"));
    system.addProject(Project(20, "Other", "", "2026-12-20"));
    system.addTeam(Team(1, 10, "Team"));
    system.addTeamStudent(1, 1);
    system.addTeamStudent(1, 2);
    system.setTeamLeader(1, 1);
    system.addTeam(Team(2, 20, "Other team"));
    system.addTeamStudent(2, 3);
    system.addTask(std::make_unique<IndividualTask>(1, 10, "Task", "", "2026-12-15", 1));
    system.addTask(std::make_unique<TeamTask>(2, 10, "Team task", "", "2026-12-15"));
    system.addTaskStudent(2, 1);
    system.addTaskStudent(2, 2);
    return system;
}

TEST(SystemTest, Empty) {
    System system;
    EXPECT_TRUE(system.valid());
    EXPECT_TRUE(system.getStudents().empty());
    EXPECT_TRUE(system.getProjects().empty());
    EXPECT_TRUE(system.getTeams().empty());
    EXPECT_TRUE(system.getTasks().empty());
    EXPECT_EQ(system.findStudent(1), nullptr);
    EXPECT_EQ(system.findProject(1), nullptr);
    EXPECT_EQ(system.findTeam(1), nullptr);
    EXPECT_EQ(system.findTask(1), nullptr);
    EXPECT_DOUBLE_EQ(system.getProgress(1), 0);
}

TEST(SystemTest, StudentIds) {
    System system;
    EXPECT_TRUE(system.addStudent(Student(1, "One", "25946")));
    EXPECT_FALSE(system.addStudent(Student(1, "Other", "25947")));
    EXPECT_FALSE(system.addStudent(Student(0, "Zero", "")));
    EXPECT_FALSE(system.addStudent(Student(-1, "Negative", "")));
    EXPECT_TRUE(system.addStudent(Student(std::numeric_limits<int>::max(), "Max", "")));
    ASSERT_NE(system.findStudent(1), nullptr);
    EXPECT_EQ(system.findStudent(1)->getName(), "One");
    EXPECT_EQ(system.getStudents().size(), 2);
}

TEST(SystemTest, ProjectIds) {
    System system = makeSystem();
    EXPECT_FALSE(system.addProject(Project(10, "Duplicate", "", "")));
    EXPECT_FALSE(system.addProject(Project(0, "Zero", "", "")));
    EXPECT_FALSE(system.addProject(Project(-1, "Negative", "", "")));
    EXPECT_EQ(system.getProjects().size(), 2);
}

TEST(SystemTest, TeamValidation) {
    System system = makeSystem();
    EXPECT_FALSE(system.addTeam(Team(1, 10, "Duplicate")));
    EXPECT_FALSE(system.addTeam(Team(0, 10, "Zero")));
    EXPECT_FALSE(system.addTeam(Team(-1, 10, "Negative")));
    EXPECT_FALSE(system.addTeam(Team(3, 99, "Missing project")));
    Team team(3, 10, "Invalid member");
    team.addStudent(99);
    EXPECT_FALSE(system.addTeam(team));
    EXPECT_TRUE(system.addTeam(Team(3, 10, "Empty team")));
    EXPECT_TRUE(system.valid());
}

TEST(SystemTest, TaskValidation) {
    System system = makeSystem();
    EXPECT_FALSE(system.addTask(nullptr));
    EXPECT_FALSE(system.addTask(std::make_unique<TeamTask>(1, 10, "Duplicate", "", "")));
    EXPECT_FALSE(system.addTask(std::make_unique<TeamTask>(0, 10, "Zero", "", "")));
    EXPECT_FALSE(system.addTask(std::make_unique<TeamTask>(-1, 10, "Negative", "", "")));
    EXPECT_FALSE(system.addTask(std::make_unique<TeamTask>(3, 99, "Missing project", "", "")));
    EXPECT_FALSE(system.addTask(std::make_unique<IndividualTask>(3, 10, "Other project", "", "", 3)));
    EXPECT_FALSE(system.addTask(std::make_unique<IndividualTask>(3, 10, "Missing student", "", "", 99)));
    EXPECT_TRUE(system.addTask(std::make_unique<IndividualTask>(3, 20, "Unassigned", "", "", 0)));
    EXPECT_TRUE(system.valid());
}

TEST(SystemTest, UpdateObjects) {
    System system = makeSystem();
    system.setProjectResult(10, "Result");
    system.setProjectStatus(10, "Done");
    system.setTaskStatus(1, "In progress");
    system.updateStudent(1, "New student", "25948");
    system.updateTeam(1, "New team");
    system.updateProject(10, "New project", "New description", "2026-12-25");
    system.updateTask(1, "New task", "New description", "2026-12-26");
    ASSERT_NE(system.findStudent(1), nullptr);
    ASSERT_NE(system.findTeam(1), nullptr);
    ASSERT_NE(system.findProject(10), nullptr);
    ASSERT_NE(system.findTask(1), nullptr);
    EXPECT_EQ(system.findStudent(1)->getName(), "New student");
    EXPECT_EQ(system.findStudent(1)->getGroup(), "25948");
    EXPECT_EQ(system.findTeam(1)->getName(), "New team");
    EXPECT_EQ(system.findTeam(1)->getLeaderId(), 1);
    EXPECT_EQ(system.findProject(10)->getName(), "New project");
    EXPECT_EQ(system.findProject(10)->getDescription(), "New description");
    EXPECT_EQ(system.findProject(10)->getDeadline(), "2026-12-25");
    EXPECT_EQ(system.findProject(10)->getStatus(), "Done");
    EXPECT_EQ(system.findProject(10)->getResult(), "Result");
    EXPECT_EQ(system.findTask(1)->getName(), "New task");
    EXPECT_EQ(system.findTask(1)->getDescription(), "New description");
    EXPECT_EQ(system.findTask(1)->getDeadline(), "2026-12-26");
    EXPECT_EQ(system.findTask(1)->getStatus(), "In progress");
    EXPECT_EQ(system.findTask(1)->getStudentIds(), (std::vector<int>{1}));
}

TEST(SystemTest, TeamMembersAndLeader) {
    System system = makeSystem();
    system.addTeamStudent(1, 99);
    system.addTeamStudent(1, 1);
    system.setTeamLeader(1, 3);
    EXPECT_EQ(system.findTeam(1)->getStudentIds(), (std::vector<int>{1, 2}));
    EXPECT_EQ(system.findTeam(1)->getLeaderId(), 1);
    system.setTeamLeader(1, 0);
    EXPECT_EQ(system.findTeam(1)->getLeaderId(), 0);
    system.setTeamLeader(1, 2);
    EXPECT_EQ(system.findTeam(1)->getLeaderId(), 2);
}

TEST(SystemTest, Assignments) {
    System system = makeSystem();
    system.addTaskStudent(1, 3);
    system.addTaskStudent(1, 99);
    EXPECT_EQ(system.findTask(1)->getStudentIds(), (std::vector<int>{1}));
    system.addTaskStudent(1, 2);
    EXPECT_EQ(system.findTask(1)->getStudentIds(), (std::vector<int>{2}));
    system.addTaskStudent(2, 2);
    system.addTaskStudent(2, 3);
    EXPECT_EQ(system.findTask(2)->getStudentIds(), (std::vector<int>{1, 2}));
    system.removeTaskStudent(1, 2);
    system.removeTaskStudent(2, 1);
    EXPECT_TRUE(system.findTask(1)->getStudentIds().empty());
    EXPECT_EQ(system.findTask(2)->getStudentIds(), (std::vector<int>{2}));
}

TEST(SystemTest, MultipleTeams) {
    System system = makeSystem();
    ASSERT_TRUE(system.addTeam(Team(3, 10, "Second team")));
    system.addTeamStudent(3, 1);
    system.removeTeamStudent(1, 1);
    EXPECT_EQ(system.findTeam(1)->getLeaderId(), 0);
    EXPECT_EQ(system.findTask(1)->getStudentIds(), (std::vector<int>{1}));
    EXPECT_EQ(system.findTask(2)->getStudentCount(), 2);
    system.removeTeamStudent(3, 1);
    EXPECT_TRUE(system.findTask(1)->getStudentIds().empty());
    EXPECT_EQ(system.findTask(2)->getStudentIds(), (std::vector<int>{2}));
    EXPECT_TRUE(system.valid());
}

TEST(SystemTest, RemoveTeam) {
    System system = makeSystem();
    ASSERT_TRUE(system.addTeam(Team(3, 10, "Second team")));
    system.addTeamStudent(3, 1);
    system.removeTeam(1);
    EXPECT_EQ(system.findTeam(1), nullptr);
    EXPECT_EQ(system.findTask(1)->getStudentIds(), (std::vector<int>{1}));
    EXPECT_EQ(system.findTask(2)->getStudentIds(), (std::vector<int>{1}));
    system.removeTeam(3);
    EXPECT_TRUE(system.findTask(1)->getStudentIds().empty());
    EXPECT_TRUE(system.findTask(2)->getStudentIds().empty());
    EXPECT_EQ(system.getStudents().size(), 3);
    EXPECT_TRUE(system.valid());
}

TEST(SystemTest, RemoveStudent) {
    System system = makeSystem();
    system.removeStudent(1);
    EXPECT_EQ(system.findStudent(1), nullptr);
    EXPECT_EQ(system.findTeam(1)->getLeaderId(), 0);
    EXPECT_EQ(system.findTeam(1)->getStudentIds(), (std::vector<int>{2}));
    EXPECT_TRUE(system.findTask(1)->getStudentIds().empty());
    EXPECT_EQ(system.findTask(2)->getStudentIds(), (std::vector<int>{2}));
    EXPECT_TRUE(system.valid());
}

TEST(SystemTest, RemoveProject) {
    System system = makeSystem();
    ASSERT_TRUE(system.addTask(std::make_unique<TeamTask>(3, 20, "Other task", "", "")));
    system.removeProject(10);
    EXPECT_EQ(system.findProject(10), nullptr);
    EXPECT_EQ(system.findTeam(1), nullptr);
    EXPECT_EQ(system.findTask(1), nullptr);
    EXPECT_EQ(system.findTask(2), nullptr);
    EXPECT_NE(system.findProject(20), nullptr);
    EXPECT_NE(system.findTeam(2), nullptr);
    EXPECT_NE(system.findTask(3), nullptr);
    EXPECT_EQ(system.getStudents().size(), 3);
    EXPECT_TRUE(system.valid());
}

TEST(SystemTest, StatusAndResult) {
    System system = makeSystem();
    system.setProjectStatus(10, "In progress");
    system.setProjectStatus(10, "To do");
    system.setTaskStatus(1, "Done");
    system.setTaskStatus(1, "New");
    system.setProjectResult(10, "Result");
    EXPECT_EQ(system.findProject(10)->getStatus(), "In progress");
    EXPECT_EQ(system.findTask(1)->getStatus(), "Done");
    EXPECT_EQ(system.findProject(10)->getResult(), "Result");
    system.setProjectResult(10, "");
    EXPECT_TRUE(system.findProject(10)->getResult().empty());
}

TEST(SystemTest, Progress) {
    System system = makeSystem();
    EXPECT_DOUBLE_EQ(system.getProgress(10), 0);
    EXPECT_DOUBLE_EQ(system.getProgress(20), 0);
    EXPECT_EQ(system.getTaskCount(10), 2);
    system.setTaskStatus(1, "Done");
    EXPECT_EQ(system.getTaskCount(10, true), 1);
    EXPECT_DOUBLE_EQ(system.getProgress(10), 50);
    ASSERT_TRUE(system.addTask(std::make_unique<TeamTask>(3, 10, "Task", "", "")));
    EXPECT_NEAR(system.getProgress(10), 100.0 / 3, 0.000001);
    system.setTaskStatus(2, "Done");
    system.removeTask(3);
    EXPECT_DOUBLE_EQ(system.getProgress(10), 100);
    EXPECT_EQ(system.findProject(10)->getStatus(), "New");
    EXPECT_DOUBLE_EQ(system.getProgress(20), 0);
    system.removeTask(1);
    system.removeTask(2);
    EXPECT_DOUBLE_EQ(system.getProgress(10), 0);
}

TEST(SystemTest, MissingObjects) {
    System system = makeSystem();
    system.removeStudent(99);
    system.removeProject(99);
    system.removeTeam(99);
    system.removeTask(99);
    system.updateStudent(99, "", "");
    system.updateProject(99, "", "", "");
    system.updateTeam(99, "");
    system.updateTask(99, "", "", "");
    system.addTeamStudent(99, 1);
    system.removeTeamStudent(99, 1);
    system.setTeamLeader(99, 1);
    system.addTaskStudent(99, 1);
    system.removeTaskStudent(99, 1);
    system.setTaskStatus(99, "Done");
    system.setProjectStatus(99, "Done");
    system.setProjectResult(99, "Result");
    EXPECT_EQ(system.getStudents().size(), 3);
    EXPECT_EQ(system.getProjects().size(), 2);
    EXPECT_EQ(system.getTeams().size(), 2);
    EXPECT_EQ(system.getTasks().size(), 2);
    EXPECT_TRUE(system.valid());
}

TEST(SystemTest, InvalidState) {
    System system = makeSystem();
    auto task = std::make_unique<TeamTask>(3, 10, "Task", "", "");
    Task* pointer = task.get();
    ASSERT_TRUE(system.addTask(std::move(task)));
    pointer->addStudent(99);
    EXPECT_FALSE(system.valid());
    pointer->removeStudent(99);
    EXPECT_TRUE(system.valid());
}
