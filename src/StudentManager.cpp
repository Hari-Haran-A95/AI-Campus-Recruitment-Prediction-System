#include "StudentManager.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>

void StudentManager::addStudent(const Student& student) {
    students.push_back(student);
}

void StudentManager::displayAllStudents() const {
    for (size_t i = 0; i < students.size(); i++) {
        students[i].displayStudent();
        std::cout << "----------------------------------------" << std::endl;
    }
}

bool StudentManager::searchStudent(std::string id) const {
    for (size_t i = 0; i < students.size(); i++) {
        if (students[i].getStudentID() == id) {
            students[i].displayStudent();
            return true;
        }
    }
    return false;
}

bool StudentManager::updateStudentCGPA(std::string id, float newCGPA) {
    for (size_t i = 0; i < students.size(); i++) {
        if (students[i].getStudentID() == id) {
            students[i].setCgpa(newCGPA);
            return true;
        }
    }
    return false;
}

bool StudentManager::deleteStudent(std::string id) {
    for (std::vector<Student>::iterator it = students.begin(); it != students.end(); ++it) {
        if (it->getStudentID() == id) {
            students.erase(it);
            return true;
        }
    }
    return false;
}

bool StudentManager::loadStudentsFromCSV(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    std::string line;
    std::getline(file, line);

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string token;
        std::vector<std::string> tokens;

        while (std::getline(ss, token, ',')) {
            tokens.push_back(token);
        }

        if (tokens.size() < 12) {
            continue;
        }

        std::string id = tokens[0];
        std::string name = tokens[1];
        std::string dept = tokens[2];
        float cgpa = std::stof(tokens[3]);
        float tenth = std::stof(tokens[4]);
        float twelfth = std::stof(tokens[5]);
        int apt = std::stoi(tokens[6]);
        int coding = std::stoi(tokens[7]);
        int comm = std::stoi(tokens[8]);
        int proj = std::stoi(tokens[9]);
        bool internship = std::stoi(tokens[10]) == 1;
        int backlogs = std::stoi(tokens[11]);

        Student s(id, name, dept, cgpa, tenth, twelfth, apt, coding, comm, proj, internship, backlogs, 0.0f, "");
        students.push_back(s);
    }

    file.close();
    return true;
}

void StudentManager::calculateAllScores() {
    for (size_t i = 0; i < students.size(); i++) {
        students[i].calculatePlacementScore();
    }
}

void StudentManager::evaluateAllStudents() {
    for (size_t i = 0; i < students.size(); i++) {
        students[i].evaluatePlacementStatus();
    }
}

void StudentManager::generatePlacementReport() const {
    if (students.empty()) {
        std::cout << "No students available for report." << std::endl;
        return;
    }

    int totalStudents = students.size();
    int eligibleCount = 0;
    int notEligibleCount = 0;
    float sumScores = 0.0f;
    float highestScore = students[0].getPlacementScore();

    for (size_t i = 0; i < students.size(); i++) {
        if (students[i].getPlacementStatus() == "Eligible") {
            eligibleCount++;
        } else {
            notEligibleCount++;
        }

        float score = students[i].getPlacementScore();
        sumScores += score;

        if (score > highestScore) {
            highestScore = score;
        }
    }

    float averageScore = sumScores / totalStudents;

    std::cout << "========== Placement Report ==========" << std::endl;
    std::cout << "Total Students: " << totalStudents << std::endl;
    std::cout << "Eligible Students: " << eligibleCount << std::endl;
    std::cout << "Not Eligible Students: " << notEligibleCount << std::endl;
    std::cout << "Average Placement Score: " << averageScore << std::endl;
    std::cout << "Highest Placement Score: " << highestScore << std::endl;
    std::cout << "=====================================" << std::endl;
}

void StudentManager::runAIPrediction(const std::string& id) const {
    int index = -1;
    for (size_t i = 0; i < students.size(); i++) {
        if (students[i].getStudentID() == id) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        std::cout << "Student not found." << std::endl;
        return;
    }

    std::ofstream file("Dataset/temp_predict.csv");
    file << "CGPA,Tenth,Twelfth,Aptitude,Coding,Comm,Projects,Internships,Backlogs" << std::endl;
    file << students[index].getCgpa() << ","
         << students[index].getTenthPercentage() << ","
         << students[index].getTwelfthPercentage() << ","
         << students[index].getAptitudeScore() << ","
         << students[index].getCodingScore() << ","
         << students[index].getCommunicationScore() << ","
         << students[index].getNumProjects() << ","
         << (students[index].getHasInternship() ? 1 : 0) << ","
         << students[index].getNumBacklogs() << std::endl;
    file.close();

    system("python Python/predict.py");

    std::ifstream resultFile("Dataset/prediction_result.txt");
    if (resultFile.is_open()) {
        std::cout << "\n--- AI Prediction Results ---" << std::endl;
        std::string line;
        while (std::getline(resultFile, line)) {
            std::cout << line << std::endl;
        }
        std::cout << "-----------------------------" << std::endl;
        resultFile.close();
    } else {
        std::cout << "Failed to read prediction result." << std::endl;
    }
}