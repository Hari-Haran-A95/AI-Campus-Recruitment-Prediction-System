# AI-Campus-Recruitment-Prediction-System
Campus Recruitment Prediction System developed using C++. Evaluates student placement eligibility through a rule-based scoring system using academic and skill-based parameters.
# AI-Powered Campus Recruitment Prediction and Career Recommendation System

A hybrid software system that combines a C++ backend with Machine Learning models developed in Python to automate campus recruitment analysis, placement prediction, and career recommendation.

---

## Overview

The AI-Powered Campus Recruitment Prediction and Career Recommendation System is designed to assist placement cells in managing student records and providing intelligent, data-driven career guidance.

The system integrates a high-performance administrative backend developed in C++ with Machine Learning models built using Python and Scikit-learn. It predicts placement scores, evaluates recruitment eligibility, and recommends suitable career roles based on academic performance and technical skills.

A lightweight file-based integration mechanism enables communication between the C++ application and Python prediction engine without requiring REST APIs or external servers. An interactive Streamlit dashboard provides an intuitive interface for placement officers and students.

---

## Key Features

- Student record management
- CSV-based dataset handling
- CRUD operations using C++
- Placement score prediction
- Placement eligibility prediction
- AI-based career recommendation
- Random Forest Machine Learning models
- Interactive Streamlit dashboard
- Student search and filtering
- Manual and ID-based prediction
- Modular project architecture

---

## System Architecture

```
                   +----------------------+
                   |   Streamlit Frontend |
                   +----------+-----------+
                              |
                              |
                   User Inputs / Dashboard
                              |
                              v
                   +----------------------+
                   |   Python ML Engine   |
                   |  Scikit-learn Models |
                   +----------+-----------+
                              |
                    File I/O Communication
                              |
                              v
                   +----------------------+
                   |     C++ Backend      |
                   | Student Management   |
                   | Placement Manager    |
                   +----------+-----------+
                              |
                              v
                        CSV Dataset
```

---

## Technology Stack

### Programming Languages

- C++
- Python

### Machine Learning

- Scikit-learn
- Random Forest Regressor
- Random Forest Classifier
- Joblib

### Python Libraries

- Pandas
- NumPy
- Streamlit

### C++ Concepts

- Object-Oriented Programming (OOP)
- Standard Template Library (STL)
- File Handling
- Modular Programming

### Development Tools

- Visual Studio Code
- Git
- GitHub

---

## Project Structure

```
AI-Campus-Recruitment-Prediction-System
│
├── Dataset/
│   └── students.csv
│
├── Docs/
│
├── Models/
│   ├── score_model.pkl
│   ├── role_model.pkl
│   ├── elig_model.pkl
│   └── features.pkl
│
├── Python/
│   ├── train_model.py
│   └── predict.py
│
├── src/
│   ├── Student.cpp
│   ├── StudentManager.cpp
│   ├── PlacementManager.cpp
│   ├── MLManager.cpp
│   └── main.cpp
│
├── stream_local.py
├── requirements.txt
├── README.md
└── .gitignore
```

---

## Machine Learning Workflow

1. Student academic and skill data are collected.
2. The C++ backend validates and processes the dataset.
3. Processed data are passed to the Python prediction engine.
4. Trained Random Forest models predict:
   - Placement Score
   - Placement Eligibility
   - Recommended Career Role
5. Predictions are displayed through the Streamlit dashboard.

---

## Dataset

The dataset contains academic and skill-related information such as:

- Student ID
- Department
- CGPA
- 10th Percentage
- 12th Percentage
- Aptitude Score
- Coding Score
- Communication Score
- Project Count
- Internship Status
- Active Backlogs

---

## Installation

Clone the repository

```bash
git clone https://github.com/Hari-Haran-A95/AI-Campus-Recruitment-Prediction-System.git
```

Move into the project directory

```bash
cd AI-Campus-Recruitment-Prediction-System
```

Install Python dependencies

```bash
pip install -r requirements.txt
```

Run the Streamlit application

```bash
streamlit run stream_local.py
```

---

## Future Enhancements

- Resume analysis using NLP
- Company recommendation engine
- Interview performance prediction
- Skill gap analysis
- Cloud deployment
- Database integration
- Authentication system
- Placement analytics dashboard

---

## Author

**Hari Haran**

GitHub: https://github.com/Hari-Haran-A95

---

## License

This project is licensed under the MIT License.