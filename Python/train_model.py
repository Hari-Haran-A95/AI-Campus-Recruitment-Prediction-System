import pandas as pd
import numpy as np
from sklearn.ensemble import RandomForestClassifier, RandomForestRegressor
import joblib
import os

np.random.seed(42)

n = 1000

cgpa = np.round(np.random.uniform(6.0, 10.0, n), 2)
tenth = np.round(np.random.uniform(60, 100, n), 2)
twelfth = np.round(np.random.uniform(60, 100, n), 2)
aptitude = np.random.randint(50, 101, n)
coding = np.random.randint(40, 101, n)
comm = np.random.randint(40, 101, n)
projects = np.random.randint(0, 6, n)
internships = np.random.randint(0, 3, n)
backlogs = np.random.randint(0, 4, n)

placement_score = (cgpa * 3.0) + (coding * 0.25) + (aptitude * 0.15) + (comm * 0.10) + (projects * 2.0) + (internships * 5.0) - (backlogs * 5.0)
placement_score = np.clip(placement_score, 0.0, 100.0)

eligibility = np.where((placement_score >= 65.0) & (backlogs == 0), 1, 0)

roles = []
for i in range(n):
    c = coding[i]
    a = aptitude[i]
    cm = comm[i]
    g = cgpa[i]
    p = projects[i]
    inter = internships[i]

    if c >= 85 and cm >= 80:
        roles.append("Full Stack Developer")
    elif c >= 85 and a >= 75:
        roles.append("Backend Developer")
    elif cm >= 85 and c >= 60:
        roles.append("Frontend Developer")
    elif a >= 85 and c >= 70:
        roles.append("ML Engineer")
    elif a >= 85 and g >= 8.5:
        roles.append("Data Scientist")
    elif a >= 80:
        roles.append("Data Analyst")
    elif c >= 80:
        roles.append("Software Developer")
    elif a >= 70 and inter >= 1:
        roles.append("AI Engineer")
    else:
        roles.append("DevOps Engineer")

df = pd.DataFrame({
    'CGPA': cgpa,
    'Tenth': tenth,
    'Twelfth': twelfth,
    'Aptitude': aptitude,
    'Coding': coding,
    'Comm': comm,
    'Projects': projects,
    'Internships': internships,
    'Backlogs': backlogs,
    'PlacementScore': np.round(placement_score, 2),
    'Eligibility': eligibility,
    'Role': roles
})

feature_columns = ['CGPA', 'Tenth', 'Twelfth', 'Aptitude', 'Coding', 'Comm', 'Projects', 'Internships', 'Backlogs']

X = df[feature_columns]
y_role = df['Role']
y_score = df['PlacementScore']
y_elig = df['Eligibility']

role_model = RandomForestClassifier(n_estimators=100, random_state=42)
role_model.fit(X, y_role)

score_model = RandomForestRegressor(n_estimators=100, random_state=42)
score_model.fit(X, y_score)

elig_model = RandomForestClassifier(n_estimators=100, random_state=42)
elig_model.fit(X, y_elig)

if not os.path.exists('Models'):
    os.makedirs('Models')

joblib.dump(role_model, 'Models/role_model.pkl')
joblib.dump(score_model, 'Models/score_model.pkl')
joblib.dump(elig_model, 'Models/elig_model.pkl')
joblib.dump(feature_columns, 'Models/features.pkl')

print("Models trained and saved successfully.")