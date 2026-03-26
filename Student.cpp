#include "Student.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <stdexcept>

Student::Student() : age(0) {}

Student::Student(const std::string& id, const std::string& name, int age)
    : id(id), name(name), age(age) {}

std::string Student::getId() const { return id; }
std::string Student::getName() const { return name; }
int Student::getAge() const { return age; }
const std::vector<Grade>& Student::getGrades() const { return grades; }

void Student::addGrade(const std::string& courseId, const std::string& courseName, float marks) {
    for (auto& g : grades) {
        if (g.courseId == courseId) {
            g.marks = marks;
            return;
        }
    }
    grades.push_back({courseId, courseName, marks});
}

bool Student::hasGradeForCourse(const std::string& courseId) const {
    for (const auto& g : grades)
        if (g.courseId == courseId) return true;
    return false;
}

float Student::getAverageMarks() const {
    if (grades.empty()) return 0.0f;
    float total = 0;
    for (const auto& g : grades) total += g.marks;
    return total / grades.size();
}

bool Student::isFailing() const {
    return getAverageMarks() < 50.0f;
}

void Student::display() const {
    std::cout << "  ID: " << id << " | Name: " << name << " | Age: " << age << "\n";
    if (grades.empty()) {
        std::cout << "  No courses enrolled.\n";
    } else {
        std::cout << "  Courses:\n";
        for (const auto& g : grades) {
            std::cout << "    [" << g.courseId << "] " << g.courseName
                      << " -> " << std::fixed << std::setprecision(1) << g.marks << "/100\n";
        }
        std::cout << "  Average: " << std::fixed << std::setprecision(2) << getAverageMarks();
        std::cout << (isFailing() ? "  ** FAILING **" : "") << "\n";
    }
}

std::string Student::serialize() const {
    std::ostringstream oss;
    oss << "STUDENT|" << id << "|" << name << "|" << age << "|" << grades.size() << "\n";
    for (const auto& g : grades) {
        oss << "GRADE|" << g.courseId << "|" << g.courseName << "|" << g.marks << "\n";
    }
    return oss.str();
}

Student Student::deserialize(const std::string& line, int gradeCount, std::vector<std::string>& gradeLines) {
    std::istringstream iss(line);
    std::string token;
    std::vector<std::string> parts;
    while (std::getline(iss, token, '|')) parts.push_back(token);

    if (parts.size() < 5) {
        throw std::invalid_argument("Invalid student format: insufficient fields");
    }

    try {
        int studentAge = std::stoi(parts[3]);
        if (studentAge < 0 || studentAge > 150) {
            throw std::invalid_argument("Invalid student age: " + parts[3]);
        }
        Student s(parts[1], parts[2], studentAge);

        for (int i = 0; i < gradeCount && i < (int)gradeLines.size(); i++) {
            std::istringstream gss(gradeLines[i]);
            std::vector<std::string> gp;
            while (std::getline(gss, token, '|')) gp.push_back(token);
            if (gp.size() == 4) {
                try {
                    float marks = std::stof(gp[3]);
                    if (marks < 0.0f || marks > 100.0f) {
                        std::cout << "    Warning: Invalid marks " << gp[3] << " for course " << gp[1] << ", skipping.\n";
                        continue;
                    }
                    s.addGrade(gp[1], gp[2], marks);
                } catch (const std::exception&) {
                    std::cout << "    Warning: Could not parse marks for course " << gp[1] << ", skipping.\n";
                }
            }
        }
        return s;
    } catch (const std::exception& e) {
        throw std::invalid_argument(std::string("Error deserializing student: ") + e.what());
    }
}
