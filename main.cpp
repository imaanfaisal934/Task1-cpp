#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>
#include <iomanip>
#include <stdexcept>
#include "Campus.h"

/**
 * Clear input buffer and failbit after failed cin operation.
 * Prevents garbage data from remaining in stream.
 */
void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}


/**
 * Get validated integer input from user within optional bounds.
 * Reprompts on invalid input (non-numeric or out of range).
 * @param prompt Message displayed to user
 * @param minVal Minimum allowed value (default INT_MIN)
 * @param maxVal Maximum allowed value (default INT_MAX)
 * @return Valid integer within specified range
 */
int getIntInput(const std::string& prompt, int minVal = std::numeric_limits<int>::min(), int maxVal = std::numeric_limits<int>::max()) {
    int val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val) {
            clearInput();
            if (val >= minVal && val <= maxVal) {
                return val;
            }
            std::cout << "  Invalid input. Please enter a number between " << minVal << " and " << maxVal << ".\n";
        } else {
            std::cout << "  Invalid input. Please enter a valid number.\n";
            clearInput();
        }
    }
}


/**
 * Get validated float input from user within specified bounds.
 * Reprompts on invalid input (non-numeric or out of range).
 * @param prompt Message displayed to user
 * @param minV Minimum allowed value (default 0)
 * @param maxV Maximum allowed value (default 100)
 * @return Valid float within [minV, maxV]
 */
float getFloatInput(const std::string& prompt, float minV = 0, float maxV = 100) {
    float val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val && val >= minV && val <= maxV) { clearInput(); return val; }
        std::cout << "  Please enter a number between " << minV << " and " << maxV << ".\n";
        clearInput();
    }
}

/**
 * Get string input from user with safe buffer handling.
 * Consumes entire line including previous input buffer.
 * @param prompt Message displayed to user
 * @return String containing user input (may be empty)
 */
std::string getStringInput(const std::string& prompt) {
    std::string val;
    std::cout << prompt;
    std::getline(std::cin, val);
    return val;
}

void printSeparator(char ch = '-', int len = 50) {
    std::cout << std::string(len, ch) << "\n";
}

const std::string DATA_FILE = "campus_data.txt";

void saveData(const std::vector<Campus>& campuses) {
    std::ofstream file(DATA_FILE);
    if (!file.is_open()) {
        std::cout << "  Error: Could not create/open save file.\n";
        return;
    }
    if (!file.good()) {
        std::cout << "  Error: File write failed.\n";
        return;
    }
    file << "TOTAL_CAMPUSES|" << campuses.size() << "\n";
    for (const auto& c : campuses) {
        if (!file.good()) {
            std::cout << "  Error: File write failed during serialization.\n";
            return;
        }
        file << c.serialize();
    }
    file.close();
    std::cout << "  Data saved successfully.\n";
}

void loadData(std::vector<Campus>& campuses) {
    std::ifstream file(DATA_FILE);
    if (!file.is_open()) {
        std::cout << "  No saved data found. Starting fresh.\n";
        return;
    }

    try {
        std::vector<std::string> lines;
        std::string line;
        while (std::getline(file, line))
            if (!line.empty()) lines.push_back(line);
        file.close();

        if (lines.empty()) return;

        std::istringstream iss(lines[0]);
        std::string token;
        std::vector<std::string> parts;
        while (std::getline(iss, token, '|')) parts.push_back(token);
        
        if (parts.size() < 2) {
            std::cout << "  Error: Invalid file format (header corrupted).\n";
            return;
        }

        int totalCampuses = 0;
        try {
            totalCampuses = std::stoi(parts[1]);
        } catch (const std::exception&) {
            std::cout << "  Error: Invalid campus count in file.\n";
            return;
        }

        int pos = 1;
        for (int i = 0; i < totalCampuses && pos < (int)lines.size(); i++) {
            campuses.push_back(Campus::deserialize(lines, pos));
        }
        std::cout << "  Loaded " << campuses.size() << " campus(es) from file.\n";
    } catch (const std::exception& e) {
        std::cout << "  Error: Failed to load file - " << e.what() << "\n";
        campuses.clear();
    }
}

// â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€
//  Find helpers
// â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€

/**
 * Find campus by ID in the campuses vector.
 * @param campuses Vector of campuses to search
 * @param id Campus ID to find
 * @return Pointer to matching Campus, or nullptr if not found
 */
Campus* findCampus(std::vector<Campus>& campuses, const std::string& id) {
    for (auto& c : campuses)
        if (c.getId() == id) return &c;
    return nullptr;
}

void addCampus(std::vector<Campus>& campuses) {
    printSeparator();
    std::string id = getStringInput("  Enter Campus ID: ");
    if (id.empty()) {
        std::cout << "  Error: Campus ID cannot be empty.\n";
        return;
    }
    if (findCampus(campuses, id)) {
        std::cout << "  A campus with this ID already exists.\n";
        return;
    }
    std::string name = getStringInput("  Enter Campus Name: ");
    if (name.empty()) {
        std::cout << "  Error: Campus name cannot be empty.\n";
        return;
    }
    campuses.emplace_back(id, name);
    std::cout << "  Campus '" << name << "' added.\n";
}

void listCampuses(const std::vector<Campus>& campuses) {
    printSeparator();
    if (campuses.empty()) { std::cout << "  No campuses added yet.\n"; return; }
    std::cout << "  Campuses:\n";
    for (const auto& c : campuses)
        std::cout << "    [" << c.getId() << "] " << c.getName()
                  << " (" << c.getStudents().size() << " students)\n";
}

void addStudentToCampus(std::vector<Campus>& campuses) {
    printSeparator();
    listCampuses(campuses);
    if (campuses.empty()) return;
    std::string campusId = getStringInput("  Select Campus ID: ");
    Campus* campus = findCampus(campuses, campusId);
    if (!campus) { std::cout << "  Campus not found.\n"; return; }

    std::string sid = getStringInput("  Student ID: ");
    if (sid.empty()) {
        std::cout << "  Error: Student ID cannot be empty.\n";
        return;
    }
    if (campus->findStudentById(sid)) { std::cout << "  Student ID already exists in this campus.\n"; return; }
    std::string sname = getStringInput("  Student Name: ");
    if (sname.empty()) {
        std::cout << "  Error: Student name cannot be empty.\n";
        return;
    }
    int age = getIntInput("  Student Age: ", 5, 100);

    campus->addStudent(Student(sid, sname, age));
    std::cout << "  Student '" << sname << "' added to " << campus->getName() << ".\n";
}

void enrollInCourse(std::vector<Campus>& campuses) {
    printSeparator();
    listCampuses(campuses);
    if (campuses.empty()) return;
    std::string campusId = getStringInput("  Campus ID: ");
    Campus* campus = findCampus(campuses, campusId);
    if (!campus) { std::cout << "  Campus not found.\n"; return; }

    std::string studentId = getStringInput("  Student ID: ");
    Student* student = campus->findStudentById(studentId);
    if (!student) { std::cout << "  Student not found.\n"; return; }

    std::string courseId = getStringInput("  Course ID: ");
    if (courseId.empty()) {
        std::cout << "  Error: Course ID cannot be empty.\n";
        return;
    }
    std::string courseName = getStringInput("  Course Name: ");
    if (courseName.empty()) {
        std::cout << "  Error: Course name cannot be empty.\n";
        return;
    }
    float marks = getFloatInput("  Marks (0-100): ", 0, 100);

    student->addGrade(courseId, courseName, marks);
    std::cout << "  Enrolled in " << courseName << " with " << marks << " marks.\n";
}

void viewCampus(std::vector<Campus>& campuses) {
    printSeparator();
    listCampuses(campuses);
    if (campuses.empty()) return;
    std::string id = getStringInput("  Campus ID to view: ");
    Campus* c = findCampus(campuses, id);
    if (!c) { std::cout << "  Campus not found.\n"; return; }
    c->display();
}

void analyticsMenu(std::vector<Campus>& campuses) {
    if (campuses.empty()) { std::cout << "  No campus data yet.\n"; return; }

    printSeparator('=');
    std::cout << "  ANALYTICS\n";
    printSeparator('=');

    // Top campus by average
    const Campus* topCampus = &campuses[0];
    for (const auto& c : campuses)
        if (c.getAverageMarks() > topCampus->getAverageMarks()) topCampus = &c;
    std::cout << "\n  Top Campus: " << topCampus->getName()
              << " (Avg: " << std::fixed << std::setprecision(2) << topCampus->getAverageMarks() << ")\n";

    // Per campus stats
    for (const auto& c : campuses) {
        printSeparator();
        std::cout << "  Campus: " << c.getName() << "\n";
        std::cout << "  Average Marks: " << std::fixed << std::setprecision(2) << c.getAverageMarks() << "\n";

        const Student* top = c.getTopStudent();
        if (top)
            std::cout << "  Top Student: " << top->getName()
                      << " (Avg: " << top->getAverageMarks() << ")\n";

        auto failing = c.getFailingStudents();
        std::cout << "  Failing Students (" << failing.size() << "):\n";
        for (const auto* s : failing)
            std::cout << "    - " << s->getName() << " | Avg: " << s->getAverageMarks() << "\n";

        // Per student averages
        std::cout << "  All Students (avg marks):\n";
        for (const auto& s : c.getStudents())
            std::cout << "    " << s.getName() << ": "
                      << std::fixed << std::setprecision(2) << s.getAverageMarks() << "\n";
    }
}

void searchMenu(std::vector<Campus>& campuses) {
    printSeparator('=');
    std::cout << "  SEARCH\n";
    printSeparator('=');
    std::cout << "  1. Search by Student ID\n";
    std::cout << "  2. Search by Course ID\n";
    std::cout << "  3. Search by Marks Range\n";
    int choice = getIntInput("  Choice: ", 1, 3);

    if (choice == 1) {
        std::string sid = getStringInput("  Student ID: ");
        bool found = false;
        for (auto& c : campuses) {
            Student* s = c.findStudentById(sid);
            if (s) {
                std::cout << "  Found in campus: " << c.getName() << "\n";
                s->display();
                found = true;
            }
        }
        if (!found) std::cout << "  No student found with ID: " << sid << "\n";

    } else if (choice == 2) {
        std::string cid = getStringInput("  Course ID: ");
        for (auto& c : campuses) {
            auto results = c.findStudentsByCourse(cid);
            if (!results.empty()) {
                std::cout << "  Campus: " << c.getName() << "\n";
                for (auto* s : results) s->display();
            }
        }

    } else if (choice == 3) { try {
        float minM = getFloatInput("  Min Average Marks: ", 0, 100);
        float maxM = getFloatInput("  Max Average Marks: ", 0, 100);
        for (auto& c : campuses) {
            auto results = c.findStudentsByMarksRange(minM, maxM);
            if (!results.empty()) {
                std::cout << "  Campus: " << c.getName() << "\n";
                for (auto* s : results) s->display();
            }
        }
        } catch (const std::exception&) {
            std::cout << "  Error: Invalid input for marks range.\n";
        }
    } else {
        std::cout << "  Invalid option.\n";
    }
}

void sortMenu(std::vector<Campus>& campuses) {
    printSeparator('=');
    listCampuses(campuses);
    if (campuses.empty()) return;
    std::string cid = getStringInput("  Campus ID to sort: ");
    Campus* c = findCampus(campuses, cid);
    if (!c) { std::cout << "  Campus not found.\n"; return; }

    std::cout << "  1. Sort by Name (A-Z)\n";
    std::cout << "  2. Sort by Average (High to Low)\n";
    std::cout << "  3. Sort by Average (Low to High)\n";
    int choice = getIntInput("  Choice: ", 1, 3);

    if (choice == 1)      c->sortStudentsByName();
    else if (choice == 2) c->sortStudentsByAverage(true);
    else if (choice == 3) c->sortStudentsByAverage(false);

    std::cout << "  Sorted. Updated view:\n";
    c->display();
}

void showMenu() {
    printSeparator('=');
    std::cout << "  MULTI-CAMPUS STUDENT PERFORMANCE SYSTEM\n";
    printSeparator('=');
    std::cout << "  1.  Add Campus\n";
    std::cout << "  2.  List Campuses\n";
    std::cout << "  3.  Add Student to Campus\n";
    std::cout << "  4.  Enroll Student in Course (Add Grade)\n";
    std::cout << "  5.  View Campus Details\n";
    std::cout << "  6.  Analytics\n";
    std::cout << "  7.  Search\n";
    std::cout << "  8.  Sort Students\n";
    std::cout << "  9.  Save Data\n";
    std::cout << "  10. Load Data\n";
    std::cout << "  0.  Exit\n";
    printSeparator();
}

int main() {
    std::vector<Campus> campuses;
    std::cout << "\nWelcome to the Multi-Campus Student Performance System\n";

    int choice;
    do {
        showMenu();
        choice = getIntInput("  Enter choice: ", 0, 10);
        std::cout << "\n";

        switch (choice) {
            case 1:  addCampus(campuses);            break;
            case 2:  listCampuses(campuses);          break;
            case 3:  addStudentToCampus(campuses);    break;
            case 4:  enrollInCourse(campuses);        break;
            case 5:  viewCampus(campuses);            break;
            case 6:  analyticsMenu(campuses);         break;
            case 7:  searchMenu(campuses);            break;
            case 8:  sortMenu(campuses);              break;
            case 9:  saveData(campuses);              break;
            case 10: loadData(campuses);              break;
            case 0:  std::cout << "  Goodbye!\n";    break;
            default: std::cout << "  Invalid choice. Try again.\n";
        }
        std::cout << "\n";
    } while (choice != 0);

    return 0;
}
