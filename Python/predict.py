import pandas as pd
import numpy as np
import joblib
import os
import sys

role_model = joblib.load('Models/role_model.pkl')
score_model = joblib.load('Models/score_model.pkl')
elig_model = joblib.load('Models/elig_model.pkl')
feature_columns = joblib.load('Models/features.pkl')

df = pd.read_csv('Dataset/temp_predict.csv')

X = df[feature_columns]

predicted_score = score_model.predict(X)[0]

predicted_elig = elig_model.predict(X)[0]

role_proba = role_model.predict_proba(X)[0]
role_classes = role_model.classes_

role_proba_list = [(role_classes[i], role_proba[i] * 100.0) for i in range(len(role_classes))]
role_proba_list.sort(key=lambda x: x[1], reverse=True)

highest_prob = role_proba_list[0][1]
threshold = highest_prob - 10.0

filtered_roles = [(role, prob) for role, prob in role_proba_list if prob >= threshold]
filtered_roles = filtered_roles[:3]

with open('Dataset/prediction_result.txt', 'w') as f:
    f.write(f"Score: {predicted_score:.2f}\n")
    if predicted_elig == 1:
        f.write("Eligibility: Eligible\n")
    else:
        f.write("Eligibility: Not Eligible\n")
    
    for i in range(len(filtered_roles)):
        role_name = filtered_roles[i][0]
        probability = filtered_roles[i][1]
        f.write(f"Role {i+1}: {role_name} ({probability:.2f}%)\n")