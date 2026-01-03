# 🚔 Crime Record Management System (OOPS Project)

A **console-based Crime Record Management System** developed using **C++ and Object-Oriented Programming (OOPS)** concepts as part of the **Object Oriented Programming semester project**.

This system allows managing crime records, suspects, and their relationships efficiently using inheritance, polymorphism, file handling, and dynamic memory management.

---

## 📌 Features

### 🔹 Crime Management
- Add **Violent Crimes**
- Add **Property Crimes**
- Search crime by ID
- Update crime status
- Delete crime records
- Display all crimes

### 🔹 Suspect Management
- Add suspects
- Search suspects by ID
- Link suspects to crimes
- Display all suspects

### 🔹 Database Utilities
- Save database to file
- View statistics:
  - Total crimes
  - Violent vs Property crimes

---

## 🧠 OOPS Concepts Used

- **Classes & Objects**
- **Inheritance**
- **Polymorphism**
- **Virtual Functions**
- **Dynamic Memory Allocation**
- **Encapsulation**
- **File Handling**
- **STL (vector, string)**

---

## 🗂️ Class Structure

- `CrimeRecord` (Base Class)
- `ViolentCrime` (Derived Class)
- `PropertyCrime` (Derived Class)
- `Suspect`
- `CrimeDatabase`
- `CrimeManagementSystem`

---

## 🛠️ Technologies Used

- **Language:** C++
- **Compiler:** GCC / MinGW / g++
- **Platform:** Windows / Linux
- **IDE:** VS Code / CodeBlocks

---

## ▶️ How to Run

### Compile
```bash
g++ main.cpp -o crime_db
