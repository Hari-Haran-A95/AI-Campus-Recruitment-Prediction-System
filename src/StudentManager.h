#ifndef STUDENTMANAGER_H
#define STUDENTMANAGER_H

#include <vector>
#include <string>
#include "Student.h"

class StudentManager {
private:
    std::vector<Student> students;

public:
    void addStudent(const Student& student);
    void displayAllStudents() const;
    bool searchStudent(std::string id) const;
    bool updateStudentCGPA(std::string id, float newCGPA);
    bool deleteStudent(std::string id);
    bool loadStudentsFromCSV(const std::string& filename);
    void calculateAllScores();
    void evaluateAllStudents();
    void generatePlacementReport() const;
    void runAIPrediction(const std::string& id) const;
};

#endif