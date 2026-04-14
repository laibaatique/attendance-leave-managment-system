
# Attendance & Leave Management System

**A C++ console application simulating organizational attendance, leave and approval workflows.**

---

## 📌 Overview

This project was developed for the Software Design and Analysis course. It simulates an organization where employees, guards, supervisors, and directors interact to manage:

- Attendance records
- Leave applications
- Approval processes
- Organizational reports

The system showcases object‑oriented design principles and persists data using text files.

---

## 🚀 Features

### 🧑‍💼 Employee Management
- Create and manage employee profiles
- Maintain supervisor-subordinate relationships
- Store identification (e.g. CNIC)

### 📊 Attendance Tracking
- Guards record check‑ins and check‑outs
- Automatic calculation of hours worked
- Monthly summaries and full history

### 🌴 Leave Management
- Apply for various leave types:
  - Casual Leave
  - Earned Leave
  - Official Leave
  - Unpaid Leave
- Balance calculations and constraint checking

### ✅ Approval Workflow
- Supervisors approve subordinate leaves
- Directors handle escalated requests
- Track pending applications

### 🔔 Notifications
- Alerts for leave status and system updates

### 📄 Reporting
- Monthly attendance reports
- Comprehensive attendance history
- Outstanding leave reports
- Low attendance reports for monitoring employee performance

File-Based Data Storage
System data is stored and retrieved from text files including:
System Roles

Employee
Responsible for maintaining attendance records and applying for leave.

Guard
Responsible for marking employee check-in and check-out times.

Supervisor
Responsible for approving leave applications submitted by subordinates.

Director
Responsible for approving higher-level leave requests and overseeing system reports.

System
Central controller responsible for managing workers, reports, attendance records, 
leave applications, and file-based storage.

---

## 🛠️ Object-Oriented Concepts

This project highlights:

- Inheritance & Polymorphism
- Abstraction & Interfaces
- Modular class design
- Dynamic memory management
- Separation of responsibilities

---

## 🧾 Technologies Used

- **C++**
- Object-Oriented Programming
- File Handling (`<fstream>`)
- STL (`vector`, `string`, `algorithm`)

