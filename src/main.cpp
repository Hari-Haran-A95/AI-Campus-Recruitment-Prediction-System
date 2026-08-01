#include "StudentManager.h"
#include "Student.h"
#include <iostream>

int main() {
    StudentManager manager;
    int choice;

    if (manager.loadStudentsFromCSV("Dataset/students.csv")) {
        std::cout << "Students loaded successfully." << std::endl;
    } else {
        std::cout << "Failed to load students.csv" << std::endl;
    }

    do {
        std::cout << "\n===== Student Placement Management System =====" << std::endl;
        std::cout << "1. Display All Students" << std::endl;
        std::cout << "2. Search Student by ID" << std::endl;
        std::cout << "3. Update Student CGPA" << std::endl;
        std::cout << "4. Calculate Placement Scores" << std::endl;
        std::cout << "5. Evaluate Placement Eligibility" << std::endl;
        std::cout << "6. Generate Placement Report" << std::endl;
        std::cout << "7. AI Career Prediction" << std::endl;
        std::cout << "8. Delete Student" << std::endl;
        std::cout << "9. Exit" << std::endl;
        std::cout << "Enter your choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1:
                manager.displayAllStudents();
                break;
            case 2: {
                std::string id;
                std::cout << "Enter Student ID: ";
                std::cin >> id;
                if (!manager.searchStudent(id)) {
                    std::cout << "Student not found." << std::endl;
                }
                break;
            }
            case 3: {
                std::string id;
                float newCGPA;
                std::cout << "Enter Student ID: ";
                std::cin >> id;
                std::cout << "Enter new CGPA: ";
                std::cin >> newCGPA;
                if (manager.updateStudentCGPA(id, newCGPA)) {
                    std::cout << "CGPA updated successfully." << std::endl;
                } else {
                    std::cout << "Student not found." << std::endl;
                }
                break;
            }
            case 4:
                manager.calculateAllScores();
                std::cout << "Placement scores calculated for all students." << std::endl;
                break;
            case 5:
                manager.evaluateAllStudents();
                std::cout << "Placement eligibility evaluated for all students." << std::endl;
                break;
            case 6:
                manager.generatePlacementReport();
                break;
            case 7: {
                std::string id;
                std::cout << "Enter Student ID: ";
                std::cin >> id;
                manager.runAIPrediction(id);
                break;
            }
            case 8: {
                std::string id;
                std::cout << "Enter Student ID: ";
                std::cin >> id;
                if (manager.deleteStudent(id)) {
                    std::cout << "Student deleted successfully." << std::endl;
                } else {
                    std::cout << "Student not found." << std::endl;
                }
                break;
            }
            case 9:
                std::cout << "Exiting..." << std::endl;
                break;
            default:
                std::cout << "Invalid choice." << std::endl;
        }
    } while (choice != 9);

    return 0;
}