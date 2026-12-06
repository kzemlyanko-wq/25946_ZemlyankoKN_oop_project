#include <gtest/gtest.h>
#include "Task.h"
#include <memory>
#include <type_traits>

TEST(TaskTest, ConstructorAndSetters) {
    IndividualTask task(1, 10, "Task", "Description", "2026-12-15", 0);
    EXPECT_EQ(task.getId(), 1);
    EXPECT_EQ(task.getProjectId(), 10);
    EXPECT_EQ(task.getName(), "Task");
    EXPECT_EQ(task.getDescription(), "Description");
    EXPECT_EQ(task.getDeadline(), "2026-12-15");
    EXPECT_EQ(task.getStatus(), "To do");
    task.setName("New name");
    task.setDescription("New description");
    task.setDeadline("2026-12-20");
    EXPECT_EQ(task.getName(), "New name");
    EXPECT_EQ(task.getDescription(), "New description");
    EXPECT_EQ(task.getDeadline(), "2026-12-20");
}

TEST(TaskTest, Status) {
    TeamTask task(1, 10, "Task", "", "2026-12-15");
    EXPECT_EQ(task.getStatus(), "To do");
    EXPECT_TRUE(task.setStatus("In progress"));
    EXPECT_EQ(task.getStatus(), "In progress");
    EXPECT_TRUE(task.setStatus("Done"));
    EXPECT_FALSE(task.setStatus("New"));
    EXPECT_FALSE(task.setStatus(""));
    EXPECT_EQ(task.getStatus(), "Done");
    EXPECT_TRUE(task.setStatus("To do"));
    EXPECT_EQ(task.getStatus(), "To do");
}

TEST(IndividualTaskTest, Student) {
    IndividualTask task(1, 10, "Task", "", "2026-12-15", 0);
    EXPECT_EQ(task.getStudentId(), 0);
    EXPECT_EQ(task.getStudentCount(), 0);
    EXPECT_TRUE(task.getStudentIds().empty());
    task.addStudent(1);
    task.addStudent(2);
    EXPECT_EQ(task.getStudentId(), 2);
    EXPECT_EQ(task.getStudentCount(), 1);
    EXPECT_EQ(task.getStudentIds(), (std::vector<int>{2}));
    task.removeStudent(1);
    EXPECT_EQ(task.getStudentId(), 2);
    task.removeStudent(2);
    EXPECT_EQ(task.getStudentCount(), 0);
    task.setStudentId(3);
    EXPECT_EQ(task.getStudentId(), 3);
}

TEST(TeamTaskTest, Students) {
    TeamTask task(1, 10, "Task", "", "2026-12-15");
    EXPECT_EQ(task.getStudentCount(), 0);
    task.addStudent(1);
    task.addStudent(2);
    task.addStudent(1);
    EXPECT_EQ(task.getStudentCount(), 2);
    EXPECT_EQ(task.getStudentIds(), (std::vector<int>{1, 2}));
    task.removeStudent(3);
    task.removeStudent(1);
    EXPECT_EQ(task.getStudentIds(), (std::vector<int>{2}));
    task.removeStudent(2);
    EXPECT_TRUE(task.getStudentIds().empty());
}

TEST(TaskTest, Polymorphism) {
    EXPECT_TRUE(std::is_abstract_v<Task>);
    EXPECT_TRUE(std::has_virtual_destructor_v<Task>);
    std::unique_ptr<Task> individual = std::make_unique<IndividualTask>(1, 10, "Task", "", "2026-12-15", 0);
    std::unique_ptr<Task> team = std::make_unique<TeamTask>(2, 10, "Task", "", "2026-12-15");
    individual->addStudent(1);
    individual->addStudent(2);
    team->addStudent(1);
    team->addStudent(2);
    EXPECT_EQ(individual->getType(), "individual");
    EXPECT_EQ(team->getType(), "team");
    EXPECT_EQ(individual->getStudentCount(), 1);
    EXPECT_EQ(team->getStudentCount(), 2);
    EXPECT_NE(dynamic_cast<IndividualTask*>(individual.get()), nullptr);
    EXPECT_NE(dynamic_cast<TeamTask*>(team.get()), nullptr);
}
