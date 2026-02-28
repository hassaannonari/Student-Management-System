# Student Gradebook and Result Analyzer

A comprehensive C++ console application designed to manage student academic records, perform automated result calculations, and generate detailed performance reports. This project was developed as a 1st-semester final project to demonstrate core programming fundamentals, including structures, file handling, and dynamic memory allocation.



---

## 🚀 Key Features

* **Dynamic Data Management:** Add new students using dynamic memory allocation and update existing records (Name/Marks).
* **Result Calculation:** Automatically computes Grade Points, Letter Grades, and $CGPA$ based on an 18-credit hour semester load.
* **Ranking System:** Generates a "Topper List" using the **Bubble Sort** algorithm to rank students by their $CGPA$.
* **Persistence:** Saves and loads data from `StudentRecords.txt` to ensure data remains available across sessions.
* **Detailed Reporting:**
    * **Individual Reports:** Generates a specific `.txt` file for each student by Roll Number.
    * **Class Reports:** Calculates class averages, pass/fail ratios, and subject-wise performance.



---

## 📂 Project Structure

For the program to function correctly, please ensure the following directories exist in the root folder:

* `/Record` — Contains the main database: `StudentRecords.txt`
* `/Reports/Individual` — Destination for individual student report cards.
* `/Reports/Class` — Destination for the `ClassReport.txt`.
* `/Rank` — Destination for the `TopperList.txt`.



---

## 🛠️ How to Build and Run

1.  **Clone the Repository:**
    ```bash
    git clone [https://github.com/YourUsername/Student-Management-System.git](https://github.com/YourUsername/Student-Management-System.git)
    ```
2.  **Compile:** Use any C++ compiler (G++ recommended).
    ```bash
    g++ main.cpp -o StudentSystem
    ```
3.  **Execute:**
    ```bash
    ./StudentSystem
    ```

---

## 🎓 Grading Scale Used

The system uses a standard university grading logic for calculating the $CGPA$:

| Marks Range | Letter Grade | Grade Point |
| :--- | :--- | :--- |
| 85 – 100 | A | 4.00 |
| 80 – 84 | A- | 3.70 |
| 75 – 79 | B+ | 3.30 |
| 70 – 74 | B | 3.00 |
| 50 – 54 | D | 1.00 |
| Below 50 | F | 0.00 |

---

**Developed by:** Muhammad Hassaan Awais  
**Major:** BS Software Engineering  
**University:** UET Lahore (New Campus)  
