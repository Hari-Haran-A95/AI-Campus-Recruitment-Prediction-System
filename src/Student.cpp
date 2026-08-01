#include "Student.h"
#include <iostream>

Student::Student()
    : studentID(""), name(""), department(""), cgpa(0.0f), tenthPercentage(0.0f),
      twelfthPercentage(0.0f), aptitudeScore(0), codingScore(0), communicationScore(0),
      numProjects(0), hasInternship(false), numBacklogs(0), placementScore(0.0f),
      placementStatus("") {}

Student::Student(std::string studentID, std::string name, std::string department, float cgpa,
                  float tenthPercentage, float twelfthPercentage, int aptitudeScore, int codingScore,
                  int communicationScore, int numProjects, bool hasInternship, int numBacklogs,
                  float placementScore, std::string placementStatus)
    : studentID(studentID), name(name), department(department), cgpa(cgpa),
      tenthPercentage(tenthPercentage), twelfthPercentage(twelfthPercentage),
      aptitudeScore(aptitudeScore), codingScore(codingScore), communicationScore(communicationScore),
      numProjects(numProjects), hasInternship(hasInternship), numBacklogs(numBacklogs),
      placementScore(placementScore), placementStatus(placementStatus) {}

std::string Student::getStudentID() const { return studentID; }
void Student::setStudentID(const std::string& studentID) { this->studentID = studentID; }

std::string Student::getName() const { return name; }
void Student::setName(const std::string& name) { this->name = name; }

std::string Student::getDepartment() const { return department; }
void Student::setDepartment(const std::string& department) { this->department = department; }

float Student::getCgpa() const { return cgpa; }
void Student::setCgpa(float cgpa) { this->cgpa = cgpa; }

float Student::getTenthPercentage() const { return tenthPercentage; }
void Student::setTenthPercentage(float tenthPercentage) { this->tenthPercentage = tenthPercentage; }

float Student::getTwelfthPercentage() const { return twelfthPercentage; }
void Student::setTwelfthPercentage(float twelfthPercentage) { this->twelfthPercentage = twelfthPercentage; }

int Student::getAptitudeScore() const { return aptitudeScore; }
void Student::setAptitudeScore(int aptitudeScore) { this->aptitudeScore = aptitudeScore; }

int Student::getCodingScore() const { return codingScore; }
void Student::setCodingScore(int codingScore) { this->codingScore = codingScore; }

int Student::getCommunicationScore() const { return communicationScore; }
void Student::setCommunicationScore(int communicationScore) { this->communicationScore = communicationScore; }

int Student::getNumProjects() const { return numProjects; }
void Student::setNumProjects(int numProjects) { this->numProjects = numProjects; }

bool Student::getHasInternship() const { return hasInternship; }
void Student::setHasInternship(bool hasInternship) { this->hasInternship = hasInternship; }

int Student::getNumBacklogs() const { return numBacklogs; }
void Student::setNumBacklogs(int numBacklogs) { this->numBacklogs = numBacklogs; }

float Student::getPlacementScore() const { return placementScore; }
void Student::setPlacementScore(float placementScore) { this->placementScore = placementScore; }

std::string Student::getPlacementStatus() const { return placementStatus; }
void Student::setPlacementStatus(const std::string& placementStatus) { this->placementStatus = placementStatus; }

void Student::displayStudent() const {
    std::cout << "Student ID: " << studentID << std::endl;
    std::cout << "Name: " << name << std::endl;
    std::cout << "Department: " << department << std::endl;
    std::cout << "CGPA: " << cgpa << std::endl;
    std::cout << "Placement Score: " << placementScore << std::endl;
    std::cout << "Placement Status: " << placementStatus << std::endl;
}

void Student::calculatePlacementScore() {
    float score = (cgpa * 3.0f) + (codingScore * 0.25f) + (aptitudeScore * 0.15f) + (communicationScore * 0.10f) + (numProjects >= 2 ? 10.0f : numProjects * 5.0f) + (hasInternship ? 10.0f : 0.0f) - (numBacklogs * 5.0f);
    if (score > 100.0f) score = 100.0f;
    if (score < 0.0f) score = 0.0f;
    placementScore = score;
}

void Student::evaluatePlacementStatus() {
    if (placementScore >= 65.0f && numBacklogs == 0) {
        placementStatus = "Eligible";
    } else {
        placementStatus = "Not Eligible";
    }
}