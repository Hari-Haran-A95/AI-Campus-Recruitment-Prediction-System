import streamlit as st
import pandas as pd
import numpy as np
import joblib
import os

st.set_page_config(page_title="AI Campus Recruitment Prediction", layout="wide")
st.title("AI Powered Campus Recruitment Prediction System")

menu = st.sidebar.radio("Navigation", ["Dashboard", "Student Prediction"])

@st.cache_data
def load_data():
    path = "Dataset/students.csv"
    if not os.path.exists(path):
        return None
    df = pd.read_csv(path)
    
    col_map = {}
    for c in df.columns:
        cl = c.lower()
        if 'intern' in cl and 'intern' not in col_map:
            col_map[c] = 'Internships'
        elif 'comm' in cl and 'comm' not in col_map:
            col_map[c] = 'Comm'
    if col_map:
        df = df.rename(columns=col_map)
    
    required = ['CGPA', 'Tenth', 'Twelfth', 'Aptitude', 'Coding', 'Comm', 'Projects', 'Internships', 'Backlogs']
    for r in required:
        if r not in df.columns:
            candidates = [c for c in df.columns if r.lower() in c.lower()]
            if candidates:
                df = df.rename(columns={candidates[0]: r})
    
    if 'Internships' in df.columns and df['Internships'].dtype == bool:
        df['Internships'] = df['Internships'].astype(int)
    
    if 'PlacementScore' not in df.columns:
        if all(c in df.columns for c in required):
            df['PlacementScore'] = (df['CGPA'] * 3.0 + df['Coding'] * 0.25 + df['Aptitude'] * 0.15 +
                                     df['Comm'] * 0.10 + df['Projects'] * 2.0 + df['Internships'] * 5.0 -
                                     df['Backlogs'] * 5.0)
            df['PlacementScore'] = df['PlacementScore'].clip(0, 100)
    
    if 'PlacementStatus' not in df.columns and 'PlacementScore' in df.columns:
        df['PlacementStatus'] = df.apply(
            lambda r: 'Eligible' if r['PlacementScore'] >= 65 and r.get('Backlogs', 0) == 0 else 'Not Eligible',
            axis=1
        )
    
    return df

if menu == "Dashboard":
    st.header("Dashboard")
    df = load_data()
    
    if df is None:
        st.error("Dataset/students.csv not found.")
    else:
        c1, c2, c3, c4, c5 = st.columns(5)
        total = len(df)
        eligible = int((df['PlacementStatus'] == 'Eligible').sum())
        
        c1.metric("Total Students", total)
        c2.metric("Eligible", eligible)
        c3.metric("Not Eligible", total - eligible)
        
        if 'PlacementScore' in df.columns:
            c4.metric("Avg Score", f"{df['PlacementScore'].mean():.2f}")
            c5.metric("Highest Score", f"{df['PlacementScore'].max():.2f}")
        else:
            c4.metric("Avg Score", "N/A")
            c5.metric("Highest Score", "N/A")
        
        st.subheader("Student Records")
        
        sf1, sf2, sf3 = st.columns(3)
        search_id = sf1.text_input("Search Student ID")
        
        dept_list = ["All"]
        if 'Department' in df.columns:
            dept_list += sorted(df['Department'].dropna().unique().tolist())
        sel_dept = sf2.selectbox("Department", dept_list)
        
        sort_opt = sf3.selectbox("Sort by", ["None", "CGPA Desc", "CGPA Asc", "Score Desc", "Score Asc"])
        
        disp = df.copy()
        
        if search_id and 'StudentID' in disp.columns:
            disp = disp[disp['StudentID'].astype(str).str.contains(search_id, case=False, na=False)]
        if sel_dept != "All" and 'Department' in disp.columns:
            disp = disp[disp['Department'] == sel_dept]
        
        if sort_opt == "CGPA Desc" and 'CGPA' in disp.columns:
            disp = disp.sort_values('CGPA', ascending=False)
        elif sort_opt == "CGPA Asc" and 'CGPA' in disp.columns:
            disp = disp.sort_values('CGPA', ascending=True)
        elif sort_opt == "Score Desc" and 'PlacementScore' in disp.columns:
            disp = disp.sort_values('PlacementScore', ascending=False)
        elif sort_opt == "Score Asc" and 'PlacementScore' in disp.columns:
            disp = disp.sort_values('PlacementScore', ascending=True)
        
        st.dataframe(disp, use_container_width=True)

elif menu == "Student Prediction":
    st.header("Student Career Prediction")
    
    mode = st.radio("Prediction Mode", ["Predict by Student ID", "Manual Input"])
    
    models_exist = all(os.path.exists(f"Models/{f}.pkl") for f in ["role_model", "score_model", "elig_model", "features"])
    
    if not models_exist:
        st.error("ML models not found. Run train_model.py first.")
    else:
        if mode == "Predict by Student ID":
            df = load_data()
            if df is not None and 'StudentID' in df.columns:
                sid = st.selectbox("Select Student ID", df['StudentID'].astype(str).tolist())
                
                if st.button("Predict"):
                    required = ['CGPA', 'Tenth', 'Twelfth', 'Aptitude', 'Coding', 'Comm', 'Projects', 'Internships', 'Backlogs']
                    row = df[df['StudentID'].astype(str) == sid].iloc[0]
                    
                    missing = [c for c in required if c not in df.columns]
                    if missing:
                        st.error(f"Missing columns: {missing}")
                    else:
                        feat = joblib.load("Models/features.pkl")
                        vals = {}
                        for c in required:
                            v = row[c]
                            vals[c] = int(v) if isinstance(v, bool) else v
                        
                        inp = pd.DataFrame([[vals[c] for c in required]], columns=feat)
                        
                        score_m = joblib.load("Models/score_model.pkl")
                        elig_m = joblib.load("Models/elig_model.pkl")
                        role_m = joblib.load("Models/role_model.pkl")
                        
                        sc = score_m.predict(inp)[0]
                        el = elig_m.predict(inp)[0]
                        proba = role_m.predict_proba(inp)[0]
                        classes = role_m.classes_
                        
                        plist = sorted([(classes[i], proba[i]*100) for i in range(len(classes))], key=lambda x: x[1], reverse=True)
                        
                        c1, c2 = st.columns(2)
                        c1.metric("Placement Score", f"{sc:.2f}")
                        if el == 1:
                            c2.success("Eligible")
                        else:
                            c2.error("Not Eligible")
                        
                        st.subheader("Recommended Roles")
                        if len(plist) > 1 and (plist[0][1] - plist[1][1]) > 20:
                            st.write(f"**{plist[0][0]}** ({plist[0][1]:.1f}%)")
                        else:
                            roles_df = pd.DataFrame(plist[:3], columns=["Role", "Confidence %"])
                            roles_df["Confidence %"] = roles_df["Confidence %"].round(1)
                            st.dataframe(roles_df, use_container_width=True)
            else:
                st.error("Dataset not loaded.")
        
        else:
            c1, c2, c3 = st.columns(3)
            with c1:
                cgpa = st.number_input("CGPA", 0.0, 10.0, 8.0, 0.1)
                aptitude = st.number_input("Aptitude", 0, 100, 75)
                coding = st.number_input("Coding", 0, 100, 80)
            with c2:
                comm = st.number_input("Communication", 0, 100, 70)
                tenth = st.number_input("10th %", 0.0, 100.0, 85.0, 0.1)
                twelfth = st.number_input("12th %", 0.0, 100.0, 82.0, 0.1)
            with c3:
                proj = st.number_input("Projects", 0, 10, 3)
                intern = st.number_input("Internships", 0, 5, 1)
                backlogs = st.number_input("Backlogs", 0, 10, 0)
            
            if st.button("Predict"):
                feat = joblib.load("Models/features.pkl")
                inp = pd.DataFrame([[cgpa, tenth, twelfth, aptitude, coding, comm, proj, intern, backlogs]], columns=feat)
                
                score_m = joblib.load("Models/score_model.pkl")
                elig_m = joblib.load("Models/elig_model.pkl")
                role_m = joblib.load("Models/role_model.pkl")
                
                sc = score_m.predict(inp)[0]
                el = elig_m.predict(inp)[0]
                proba = role_m.predict_proba(inp)[0]
                classes = role_m.classes_
                
                plist = sorted([(classes[i], proba[i]*100) for i in range(len(classes))], key=lambda x: x[1], reverse=True)
                
                c1, c2 = st.columns(2)
                c1.metric("Placement Score", f"{sc:.2f}")
                if el == 1:
                    c2.success("Eligible")
                else:
                    c2.error("Not Eligible")
                
                st.subheader("Recommended Roles")
                if len(plist) > 1 and (plist[0][1] - plist[1][1]) > 20:
                    st.write(f"**{plist[0][0]}** ({plist[0][1]:.1f}%)")
                else:
                    roles_df = pd.DataFrame(plist[:3], columns=["Role", "Confidence %"])
                    roles_df["Confidence %"] = roles_df["Confidence %"].round(1)
                    st.dataframe(roles_df, use_container_width=True)