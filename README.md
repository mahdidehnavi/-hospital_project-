# Hospital Management System

A C++ console-based hospital management system that handles patient registration, emergency triage, mental health assessment, blood donation, and blood bank management.

## Features
- User registration and login with password validation
- Patient information entry (personal and medical data)
- Emergency symptom detection and GCS (Glasgow Coma Scale) scoring
- Mental health assessment (Anxiety, Depression, Stress)
- Pediatrics department referral based on age and BMI
- Blood type prediction based on parents' blood types
- Blood donation and blood bank inventory management
- Admin panel for managing admitted/discharged patients
- Visitor access with time-based restrictions (9:00 - 18:00)

## How to Compile and Run
```bash
g++ -std=c++11 main.cpp -o hospital
./hospital
