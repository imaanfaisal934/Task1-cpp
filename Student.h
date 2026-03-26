#pragma once
#include <string>
#include <vector>

/* Grade represents a student's performance in a course */
struct Grade {
    std::string courseId;
    std::string courseName;
    float marks;
};

/**
 * Student class represents a student with personal information and course grades.
 * Provides grade management, analytics, and file I/O capabilities.
 */
class Student {
private:
    std::string id;
    std::string name;
    int age;
    std::vector<Grade> grades;

public:
    Student();
    Student(const std::string& id, const std::string& name, int age);

    /* Retrieve student ID */
    std::string getId() const;
    /* Retrieve student name */
    std::string getName() const;
    /* Retrieve student age */
    int getAge() const;
    /* Retrieve student's grades and course history */
    const std::vector<Grade>& getGrades() const;

    /* Add or update grade for a course (overwrites if course already exists) */
    void addGrade(const std::string& courseId, const std::string& courseName, float marks);
    /* Check if student is enrolled in a specific course */
    bool hasGradeForCourse(const std::string& courseId) const;
    /* Calculate average marks across all courses */
    float getAverageMarks() const;
    /* Check if student is failing (average < 50) */
    bool isFailing() const;

    /* Display student information and grades to console */
    void display() const;

    /* Serialize student data to formatted string for file storage */
    std::string serialize() const;
    /* Deserialize student from file format string (may throw on invalid data) */
    static Student deserialize(const std::string& line, int gradeCount, std::vector<std::string>& gradeLines);
};
