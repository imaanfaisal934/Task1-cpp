#pragma once
#include "Student.h"
#include <string>
#include <vector>

/**
 * Campus class represents an educational campus with student enrollment.
 * Provides student management, search, sorting, and analytics capabilities.
 */
class Campus {
private:
    std::string id;
    std::string name;
    std::vector<Student> students;

public:
    Campus();
    Campus(const std::string& id, const std::string& name);

    /* Retrieve campus ID */
    std::string getId() const;
    /* Retrieve campus name */
    std::string getName() const;
    /* Retrieve mutable reference to student list for editing */
    std::vector<Student>& getStudents();
    /* Retrieve const reference to student list for reading */
    const std::vector<Student>& getStudents() const;

    /* Add student to campus, returns false if duplicate student ID exists */
    bool addStudent(const Student& s);
    /* Find and return pointer to student by ID, or nullptr if not found */
    Student* findStudentById(const std::string& studentId);
    /* Find all students enrolled in a specific course */
    std::vector<Student*> findStudentsByCourse(const std::string& courseId);
    /* Find all students with average marks within specified range */
    std::vector<Student*> findStudentsByMarksRange(float minMarks, float maxMarks);

    /* Calculate average marks across all students in campus */
    float getAverageMarks() const;
    /* Get pointer to top performing student, or nullptr if no students */
    const Student* getTopStudent() const;
    /* Get list of all failing students (average < 50) */
    std::vector<const Student*> getFailingStudents() const;

    /* Sort students alphabetically by name */
    void sortStudentsByName();
    /* Sort students by average marks (true=descending, false=ascending) */
    void sortStudentsByAverage(bool descending = true);

    /* Display campus information and all students */
    void display() const;

    /* Serialize campus data to formatted string for file storage */
    std::string serialize() const;
    /* Deserialize campus from file format (may throw on invalid data) */
    static Campus deserialize(std::vector<std::string>& lines, int& pos);
};
