#ifndef STUDENT_H
#define STUDENT_H

#include <string>

class Student {
private:
    std::string studentID;
    std::string name;
    std::string department;
    float cgpa;
    float tenthPercentage;
    float twelfthPercentage;
    int aptitudeScore;
    int codingScore;
    int communicationScore;
    int numProjects;
    bool hasInternship;
    int numBacklogs;
    float placementScore;
    std::string placementStatus;

public:
    Student();
    Student(std::string studentID, std::string name, std::string department, float cgpa,
            float tenthPercentage, float twelfthPercentage, int aptitudeScore, int codingScore,
            int communicationScore, int numProjects, bool hasInternship, int numBacklogs,
            float placementScore, std::string placementStatus);

    std::string getStudentID() const;
    void setStudentID(const std::string& studentID);

    std::string getName() const;
    void setName(const std::string& name);

    std::string getDepartment() const;
    void setDepartment(const std::string& department);

    float getCgpa() const;
    void setCgpa(float cgpa);

    float getTenthPercentage() const;
    void setTenthPercentage(float tenthPercentage);

    float getTwelfthPercentage() const;
    void setTwelfthPercentage(float twelfthPercentage);

    int getAptitudeScore() const;
    void setAptitudeScore(int aptitudeScore);

    int getCodingScore() const;
    void setCodingScore(int codingScore);

    int getCommunicationScore() const;
    void setCommunicationScore(int communicationScore);

    int getNumProjects() const;
    void setNumProjects(int numProjects);

    bool getHasInternship() const;
    void setHasInternship(bool hasInternship);

    int getNumBacklogs() const;
    void setNumBacklogs(int numBacklogs);

    float getPlacementScore() const;
    void setPlacementScore(float placementScore);

    std::string getPlacementStatus() const;
    void setPlacementStatus(const std::string& placementStatus);

    void displayStudent() const;
    void calculatePlacementScore();
    void evaluatePlacementStatus();
};

#endif