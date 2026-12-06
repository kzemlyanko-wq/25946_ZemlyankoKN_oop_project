#include <gtest/gtest.h>
#include "Student.h"

TEST(StudentTest, Constructor) {
    Student student(1, "Student One", "25946");
    EXPECT_EQ(student.getId(), 1);
    EXPECT_EQ(student.getName(), "Student One");
    EXPECT_EQ(student.getGroup(), "25946");
}

TEST(StudentTest, Setters) {
    Student student(1, "Student One", "25946");
    student.setName("Student Two");
    student.setGroup("25947");
    EXPECT_EQ(student.getName(), "Student Two");
    EXPECT_EQ(student.getGroup(), "25947");
    EXPECT_EQ(student.getId(), 1);
}

TEST(StudentTest, EmptyAndUnicodeFields) {
    Student student(2, "Студент", "");
    EXPECT_EQ(student.getName(), "Студент");
    EXPECT_TRUE(student.getGroup().empty());
    student.setName("");
    EXPECT_TRUE(student.getName().empty());
}
