#include <gtest/gtest.h>
#include "Project.h"

TEST(ProjectTest, Constructor) {
    Project project(10, "Project", "Description", "2026-12-15");
    EXPECT_EQ(project.getId(), 10);
    EXPECT_EQ(project.getName(), "Project");
    EXPECT_EQ(project.getDescription(), "Description");
    EXPECT_EQ(project.getDeadline(), "2026-12-15");
    EXPECT_EQ(project.getStatus(), "New");
    EXPECT_TRUE(project.getResult().empty());
}

TEST(ProjectTest, Setters) {
    Project project(10, "Project", "Description", "2026-12-15");
    project.setName("New name");
    project.setDescription("New description");
    project.setDeadline("2026-12-20");
    project.setResult("Результат\nВторая строка");
    EXPECT_EQ(project.getName(), "New name");
    EXPECT_EQ(project.getDescription(), "New description");
    EXPECT_EQ(project.getDeadline(), "2026-12-20");
    EXPECT_EQ(project.getResult(), "Результат\nВторая строка");
    project.setResult("");
    EXPECT_TRUE(project.getResult().empty());
    EXPECT_EQ(project.getId(), 10);
}

TEST(ProjectTest, Status) {
    Project project(10, "Project", "", "2026-12-15");
    EXPECT_TRUE(project.setStatus("In progress"));
    EXPECT_EQ(project.getStatus(), "In progress");
    EXPECT_TRUE(project.setStatus("Done"));
    EXPECT_FALSE(project.setStatus("To do"));
    EXPECT_FALSE(project.setStatus(""));
    EXPECT_EQ(project.getStatus(), "Done");
    EXPECT_TRUE(project.setStatus("New"));
    EXPECT_EQ(project.getStatus(), "New");
}
