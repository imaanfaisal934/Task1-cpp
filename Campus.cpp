#include "Campus.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <algorithm>

Campus::Campus() {}
Campus::Campus(const std::string& id, const std::string& name) : id(id), name(name) {}

std::string Campus::getId() const { return id; }
std::string Campus::getName() const { return name; }
std::vector<Student>& Campus::getStudents() { return students; }
const std::vector<Student>& Campus::getStudents() const { return students; }

bool Campus::addStudent(const Student& s) {
    for (const auto& st : students) {
        if (st.getId() == s.getId()) return false; // duplicate
    }
    students.push_back(s);
    return true;
}

Student* Campus::findStudentById(const std::string& studentId) {
    for (auto& s : students)
        if (s.getId() == studentId) return &s;
    return nullptr;
}

std::vector<Student*> Campus::findStudentsByCourse(const std::string& courseId) {
    std::vector<Student*> result;
    for (auto& s : students)
        if (s.hasGradeForCourse(courseId)) result.push_back(&s);
    return result;
}

std::vector<Student*> Campus::findStudentsByMarksRange(float minMarks, float maxMarks) {
    std::vector<Student*> result;
    if (minMarks < 0.0f || maxMarks > 100.0f || minMarks > maxMarks) {
        return result;
    }
    for (auto& s : students) {
        float avg = s.getAverageMarks();
        if (avg >= minMarks && avg <= maxMarks) result.push_back(&s);
    }
    return result;
}

float Campus::getAverageMarks() const {
    if (students.empty()) return 0.0f;
    float total = 0;
    for (const auto& s : students) total += s.getAverageMarks();
    return total / students.size();
}

const Student* Campus::getTopStudent() const {
    if (students.empty()) return nullptr;
    const Student* top = &students[0];
    for (const auto& s : students)
        if (s.getAverageMarks() > top->getAverageMarks()) top = &s;
    return top;
}

std::vector<const Student*> Campus::getFailingStudents() const {
    std::vector<const Student*> result;
    for (const auto& s : students)
        if (s.isFailing()) result.push_back(&s);
    return result;
}

void Campus::sortStudentsByName() {
    int n = students.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (students[j].getName() > students[j + 1].getName())
                std::swap(students[j], students[j + 1]);
        }
    }
}

void Campus::sortStudentsByAverage(bool descending) {
    int n = students.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            bool shouldSwap = descending
                ? students[j].getAverageMarks() < students[j + 1].getAverageMarks()
                : students[j].getAverageMarks() > students[j + 1].getAverageMarks();
            if (shouldSwap) std::swap(students[j], students[j + 1]);
        }
    }
}

void Campus::display() const {
    std::cout << "\n=== Campus: " << name << " (ID: " << id << ") ===\n";
    std::cout << "Total Students: " << students.size() << "\n";
    std::cout << "Campus Average: " << std::fixed << std::setprecision(2) << getAverageMarks() << "\n";
    if (students.empty()) {
        std::cout << "  (No students enrolled)\n";
    } else {
        for (const auto& s : students) {
            std::cout << "\n";
            s.display();
        }
    }
}

std::string Campus::serialize() const {
    std::ostringstream oss;
    oss << "CAMPUS|" << id << "|" << name << "|" << students.size() << "\n";
    for (const auto& s : students) oss << s.serialize();
    return oss.str();
}

Campus Campus::deserialize(std::vector<std::string>& lines, int& pos) {
    if (pos >= (int)lines.size()) {
        throw std::invalid_argument("Unexpected end of file while reading campus");
    }

    try {
        std::istringstream iss(lines[pos++]);
        std::string token;
        std::vector<std::string> parts;
        while (std::getline(iss, token, '|')) parts.push_back(token);

        if (parts.size() < 4) {
            throw std::invalid_argument("Invalid campus format: insufficient fields");
        }

        Campus c(parts[1], parts[2]);
        int studentCount = 0;
        try {
            studentCount = std::stoi(parts[3]);
        } catch (const std::exception&) {
            throw std::invalid_argument("Invalid student count: " + parts[3]);
        }

        if (studentCount < 0) {
            throw std::invalid_argument("Negative student count: " + parts[3]);
        }

        for (int i = 0; i < studentCount; i++) {
            if (pos >= (int)lines.size()) {
                throw std::invalid_argument("Unexpected end of file while reading students");
            }

            std::string studentLine = lines[pos++];
            std::istringstream siss(studentLine);
            std::vector<std::string> sp;
            while (std::getline(siss, token, '|')) sp.push_back(token);
            
            if (sp.size() < 5) {
                std::cout << "    Warning: Malformed student entry, skipping.\n";
                pos--;
                i--;
                continue;
            }

            int gradeCount = 0;
            try {
                gradeCount = std::stoi(sp[4]);
            } catch (const std::exception&) {
                std::cout << "    Warning: Invalid grade count for student " << sp[1] << ", skipping.\n";
                pos--;
                i--;
                continue;
            }

            if (gradeCount < 0) {
                gradeCount = 0;
            }

            std::vector<std::string> gradeLines;
            for (int g = 0; g < gradeCount && pos < (int)lines.size(); g++) {
                gradeLines.push_back(lines[pos++]);
            }

            try {
                c.addStudent(Student::deserialize(studentLine, gradeCount, gradeLines));
            } catch (const std::exception& e) {
                std::cout << "    Warning: " << e.what() << ", skipping student.\n";
            }
        }
        return c;
    } catch (const std::exception& e) {
        throw std::invalid_argument(std::string("Error deserializing campus: ") + e.what());
    }
}
