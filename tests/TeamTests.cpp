#include <gtest/gtest.h>
#include "Team.h"

TEST(TeamTest, ConstructorAndName) {
    Team team(1, 10, "Team One");
    EXPECT_EQ(team.getId(), 1);
    EXPECT_EQ(team.getProjectId(), 10);
    EXPECT_EQ(team.getName(), "Team One");
    EXPECT_TRUE(team.getStudentIds().empty());
    EXPECT_EQ(team.getLeaderId(), 0);
    team.setName("Team Two");
    EXPECT_EQ(team.getName(), "Team Two");
}

TEST(TeamTest, Students) {
    Team team(1, 10, "Team");
    team.addStudent(1);
    team.addStudent(2);
    team.addStudent(1);
    EXPECT_EQ(team.getStudentIds(), (std::vector<int>{1, 2}));
    EXPECT_TRUE(team.hasStudent(1));
    EXPECT_FALSE(team.hasStudent(3));
    team.removeStudent(3);
    team.removeStudent(1);
    EXPECT_EQ(team.getStudentIds(), (std::vector<int>{2}));
}

TEST(TeamTest, Leader) {
    Team team(1, 10, "Team");
    team.addStudent(1);
    team.addStudent(2);
    team.setLeader(1);
    EXPECT_EQ(team.getLeaderId(), 1);
    team.setLeader(3);
    EXPECT_EQ(team.getLeaderId(), 1);
    team.removeStudent(2);
    EXPECT_EQ(team.getLeaderId(), 1);
    team.setLeader(0);
    EXPECT_EQ(team.getLeaderId(), 0);
    EXPECT_TRUE(team.hasStudent(1));
    team.setLeader(1);
    team.removeStudent(1);
    EXPECT_EQ(team.getLeaderId(), 0);
}
