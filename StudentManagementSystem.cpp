/*
Developed by
 Muhammad Hassaan Awais
*/
// Student Gradebook and Result Analyzer

//Including the required header files
#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <limits>
#include <cstdlib>

using namespace std;

//Subject that are studied during the semester
string SubjectNames[] = {"PF", "PF Lab", "AICT", "AICT Lab", "AP", "AP Lab", "DM", "CAL"};

//Following are the Structures used in the Project
//Following is the structure of Subject that contains information about subjects
struct Subject
{
    string name;
    float marks;
    bool pass;
    float gradePoint;
    string letterGrade;
};

//Following structure contains the information abaout the Students
struct Student
{
    string name;
    int rollNo;
    float cgpa;
    Subject subject[8];
    string status;
};

// --- Function Prototypes ---
void assignGrade(Subject &sub);
void inputData(Student s[], int current, int size);
float computePoints(int marks);
void resultCalculation(Student &s);
void rankCalculation(Student s[], int size);
void saveToFile(Student s[], int current);
void loadFromFile(Student *&s, int &current);
void classPerformanceReport(Student s[], int current);
void generateIndividualReport(Student &s);
void searchAndUpdate(Student s[], int current);


//---------------------MAIN FUNCTION-----------------------------------
int main()
{
    //Structure Pointer Declaration.
    Student *s = NULL;
    int current = 0;
    bool flag = true;

    //Calling Saved Dat from Record/StudentRecords.txt into the structure
    loadFromFile(s, current);

    do
    {
        //Clearing the stuff on the terminal to display clean menu
        system("cls");

        int option;
        cout << "*******************Welcome to Student Management System!***************************" << endl;
        cout << "[1] Add Student Details" << endl;
        cout << "[2] Search and Update Student Data" << endl;
        cout << "[3] Generate Topper List & Rankings" << endl;
        cout << "[4] Generate Class Performance Report" << endl;
        cout << "[5] Generate Individual Student Report" << endl;
        cout << "[6] Save and Exit" << endl;
        cout<<"Enter your choice: ";
        cin >> option;

        if (option == 1)
        {
            int size;
            cout << "Enter how many students to add: ";
            cin >> size;

            //Dynamic Allocation of Memory for the Student Strucutre
            Student *temp = new Student[current + size];

            //Logic for writing the old data into the new structure and moving pointer to the end of the structure so that new students can be added
            for (int i = 0; i < current; i++)
            {
                temp[i] = s[i];
            }

            if (current > 0)
            {
                delete[] s;
            }

            s = temp;
            inputData(s, current, size);
            current = current + size;
        }
        else if (option == 2)
        {
            searchAndUpdate(s, current);
        }
        else if (option == 3)
        {
            rankCalculation(s, current);
            cout << "\nRankings calculated and TopperList.txt generated!" << endl;
        }
        else if (option == 4)
        {
            classPerformanceReport(s, current);
            cout << "\nReports/Class/ClassReport.txt has been generated!" << endl;
        }
        else if (option == 5)
        {
            int roll;
            cout << "Enter Roll Number: ";
            cin >> roll;

            bool found = false;

            for (int i = 0; i < current; i++)
            {
                if (s[i].rollNo == roll)
                {
                    generateIndividualReport(s[i]);
                    found = true;
                    break;
                }
            }

            if (!found)
            {
                cout << "Student not found!" << endl;
            }
        }

        if (option >= 1 && option <= 5)
        {
            //Detecting Enter Key to move to the main menu of the program again
            cout << "\nOperation complete. Press Enter to return to menu...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
        }
        else if (option == 6)
        {
            if (current > 0)
            {
                saveToFile(s, current);
            }
            flag = false;
        }else{
            //Wrong Choice entered input validation
            cout<<"Invalid Option! Enter the choice again..."<<endl;
        }

    } while (flag);
    //Deleting the allocated memory stuff
    delete[] s;
    return 0;
}

// Function to handle grade logic in one place
void assignGrade(Subject &sub)
{
    //computing grade points
    sub.gradePoint = computePoints(sub.marks);

    if (sub.marks >= 50)
        sub.pass = true;
    else
        sub.pass = false;

    float m = sub.marks;
    //Assigning Grades on the basis of marks
    if (m >= 85) sub.letterGrade = "A";
    else if (m >= 80) sub.letterGrade = "A-";
    else if (m >= 75) sub.letterGrade = "B+";
    else if (m >= 70) sub.letterGrade = "B";
    else if (m >= 65) sub.letterGrade = "B-";
    else if (m >= 61) sub.letterGrade = "C+";
    else if (m >= 58) sub.letterGrade = "C";
    else if (m >= 55) sub.letterGrade = "C-";
    else if (m >= 50) sub.letterGrade = "D";
    else sub.letterGrade = "F";
}

//Functino for inputting the data into the structure using the size and pointer location
void inputData(Student s[], int current, int size)
{
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = current; i < current + size; i++)
    {
        cout << "Name for Student " << i + 1 << ": ";
        getline(cin, s[i].name);

        //Input Validation for Roll no. that it shouldn't be negative
        do{
        cout << "Roll no: ";
        cin >> s[i].rollNo;
        if(s[i].rollNo>=0){
            break;
        }
    }
        while(true);

        //Input Validation for the Marks that it should be in range 0 to 100
        for (int j = 0; j < 8; j++)
        {
            s[i].subject[j].name = SubjectNames[j];
            cout << "Marks for " << SubjectNames[j] << ": ";
            cin >> s[i].subject[j].marks;

            assignGrade(s[i].subject[j]);
        }

        //Calculating the results.
        resultCalculation(s[i]);
        cin.ignore();
    }
}

//Function that loads the information from file to the Student Structure
void loadFromFile(Student *&s, int &current)
{
    //Opening file
    ifstream inFile("Record/StudentRecords.txt");

    if (!inFile)
        return;

    string line;
    int count = 0;

    while (getline(inFile, line))
    {
        if (line != "")
            count++;
    }

    inFile.clear();
    inFile.seekg(0);

    delete[] s;
    s = new Student[count];
    current = count;

    for (int i = 0; i < current; i++)
    {
        getline(inFile, s[i].name, ',');
        inFile >> s[i].rollNo;
        inFile.ignore();
        inFile >> s[i].cgpa;
        inFile.ignore();
        getline(inFile, s[i].status, ',');

        for (int j = 0; j < 8; j++)
        {
            inFile >> s[i].subject[j].marks;
            if (j < 7) inFile.ignore();

            s[i].subject[j].name = SubjectNames[j];
            assignGrade(s[i].subject[j]);
        }

        inFile.ignore(100, '\n');
        resultCalculation(s[i]);
    }

    inFile.close();
}

//Computing the Grade Points of the Student using their marks
float computePoints(int marks)
{
    if (marks >= 85) return 4.00;
    else if (marks >= 80) return 3.70;
    else if (marks >= 75) return 3.30;
    else if (marks >= 70) return 3.00;
    else if (marks >= 65) return 2.70;
    else if (marks >= 61) return 2.30;
    else if (marks >= 58) return 2.00;
    else if (marks >= 55) return 1.70;
    else if (marks >= 50) return 1.00;
    else return 0.00;
}

//Calculating the Result of the Student, their Pass/Fail status and no of subject they passed
void resultCalculation(Student &s)
{
    float totalPoints = 0;
    int subjectsPassed = 0;
    int credits[] = {3, 1, 3, 1, 2, 1, 3, 3};

    for (int i = 0; i < 8; i++)
    {
        totalPoints = totalPoints + (s.subject[i].gradePoint * credits[i]);

        if (s.subject[i].pass)
            subjectsPassed++;
    }

    s.cgpa = totalPoints / 18.0;

    if (subjectsPassed == 8)
        s.status = "Pass";
    else
        s.status = "Probation/Fail";
}

//Calculating the rank of the students by sorting the array using bubble sort algorithm
void rankCalculation(Student s[], int size)
{
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = 0; j < size - i - 1; j++)
        {
            if (s[j].cgpa < s[j + 1].cgpa)
            {
                Student temp = s[j];
                s[j] = s[j + 1];
                s[j + 1] = temp;
            }
        }
    }

    //Saving the Topper Names and their details in the file TopperList.txt
    ofstream topperFile("Rank/TopperList.txt");

    topperFile << "========== TOPPER LIST ==========" << endl;
    topperFile << left << setw(10) << "Rank" << setw(30) << "Name" << "CGPA" << endl;

    for (int i = 0; i < size && i < 5; i++)
    {
        topperFile << left << setw(10) << i + 1
                   << setw(30) << s[i].name
                   << fixed << setprecision(2) << s[i].cgpa << endl;
    }

    topperFile.close();

    //Displaying Topper List output on the console
    cout << "========== TOPPER LIST ==========" << endl;
    cout << left << setw(10) << "Rank" << setw(30) << "Name" << "CGPA" << endl;

    for (int i = 0; i < size && i < 5; i++)
    {
        cout << left << setw(10) << i + 1
                   << setw(30) << s[i].name
                   << fixed << setprecision(2) << s[i].cgpa << endl;
    }
}

//Following function saves the content of the Student structure into the file
void saveToFile(Student s[], int current)
{
    ofstream outFile("Record/StudentRecords.txt");

    if (!outFile)
        return;

    for (int i = 0; i < current; i++)
    {
        outFile << s[i].name << "," << s[i].rollNo << ","
                << s[i].cgpa << "," << s[i].status;

        for (int j = 0; j < 8; j++)
        {
            outFile << "," << s[i].subject[j].marks;
        }

        outFile << endl;
    }

    outFile.close();
    cout << "Database updated successfully!" << endl;
}

//FOllowing function displays and saves the Class Performance (avg, rank etc)
void classPerformanceReport(Student s[], int current)
{
    // Checking if there are students in the Database
    if (current == 0)
        return;

        //Writing Data in the file
    ofstream classFile("Reports/Class/ClassReport.txt");

    classFile << "========== CLASS PERFORMANCE REPORT ==========" << endl;

    int totalPass = 0;
    int totalFail = 0;

    for (int i = 0; i < current; i++)
    {
        if (s[i].status == "Pass")
            totalPass++;
        else
            totalFail++;
    }

    classFile << "Total Students: " << current << endl;
    classFile << "Overall Pass: " << totalPass
              << " | Overall Fail: " << totalFail << endl;

    classFile << "Pass to Fail Ratio: "
              << fixed << setprecision(2)
              << (float)totalPass / (totalFail == 0 ? 1 : totalFail) << endl;

    classFile << "-----------------------------------------------" << endl;
    classFile << left << setw(15) << "Subject"
              << setw(10) << "Avg" << "Pass%" << endl;

    for (int j = 0; j < 8; j++)
    {
        float total = 0;
        int passCount = 0;

        for (int i = 0; i < current; i++)
        {
            total = total + s[i].subject[j].marks;

            if (s[i].subject[j].pass)
                passCount++;
        }

        classFile << left << setw(15) << SubjectNames[j]
                  << setw(10) << (total / current)
                  << ((float)passCount / current) * 100 << "%" << endl;
    }

    classFile.close();

    // Displaying the Class performance on the console
     cout << "========== CLASS PERFORMANCE REPORT ==========" << endl;

    cout << "Total Students: " << current << endl;
    cout << "Overall Pass: " << totalPass
              << " | Overall Fail: " << totalFail << endl;

    cout << "Pass to Fail Ratio: "
              << fixed << setprecision(2)
              << (float)totalPass / (totalFail == 0 ? 1 : totalFail) << endl;

    cout << "-----------------------------------------------" << endl;
    cout << left << setw(15) << "Subject"
              << setw(10) << "Avg" << "Pass%" << endl;

    for (int j = 0; j < 8; j++)
    {
        float total = 0;
        int passCount = 0;

        for (int i = 0; i < current; i++)
        {
            total = total + s[i].subject[j].marks;

            if (s[i].subject[j].pass)
                passCount++;
        }

        cout << left << setw(15) << SubjectNames[j]
                  << setw(10) << (total / current)
                  << ((float)passCount / current) * 100 << "%" << endl;
    }

}


//Following function saves and displays the report of individual student
void generateIndividualReport(Student &s)
{
    //Writing the Report data into the file by creating the new file
    string fileName = "Reports/Individual/"+to_string(s.rollNo) + "_Report.txt";

    ofstream report(fileName);

    report << "STUDENT SEMESTER REPORT" << endl;
    report << "Name: " << s.name << " | Roll: " << s.rollNo << endl;
    report << "------------------------------------" << endl;

    for (int i = 0; i < 8; i++)
    {
        report << left << setw(15) << s.subject[i].name
               << s.subject[i].marks
               << " (" << s.subject[i].letterGrade << ")" << endl;
    }

    report << "------------------------------------" << endl;
    report << "CGPA: " << fixed << setprecision(2) << s.cgpa
           << " | Result: " << s.status << endl;

    report.close();

    //Displaying the Student Report on the Console
    cout << "STUDENT SEMESTER REPORT" << endl;
    cout << "Name: " << s.name << " | Roll: " << s.rollNo << endl;
    cout << "------------------------------------" << endl;

    for (int i = 0; i < 8; i++)
    {
        cout << left << setw(15) << s.subject[i].name
               << s.subject[i].marks
               << " (" << s.subject[i].letterGrade << ")" << endl;
    }

    cout << "------------------------------------" << endl;
    cout << "CGPA: " << fixed << setprecision(2) << s.cgpa
           << " | Result: " << s.status << endl;
    cout << "Individual report generated: " << fileName << endl;
}

//Following function searches the student and updates his information
void searchAndUpdate(Student s[], int current)
{
    int roll;
    cout << "Enter Roll Number: ";
    cin >> roll;

    for (int i = 0; i < current; i++)
    {
        if (s[i].rollNo == roll)
        {
            cout << "Updating " << s[i].name <<endl<< "[1] Name"<<endl<<"[2] Marks"<<endl;
            int choice;
            cin >> choice;

            if (choice == 1)
            {
                cout<<"Enter your Name: ";
                cin.ignore();
                getline(cin, s[i].name);
            }
            else if(choice == 2)
            {
                for (int j = 0; j < 8; j++)
                {
                    do{
                        if(s[i].subject[j].marks>100 || s[i].subject[j].marks<0){
                            cout<<"Invalid Marks! Please Enter marks between 0-100: "<<endl;
                        }
                    cout << "New marks for " << SubjectNames[j] << ": ";
                    cin >> s[i].subject[j].marks;
                    assignGrade(s[i].subject[j]);
                }while(s[i].subject[j].marks>100 || s[i].subject[j].marks<0);
            }

                resultCalculation(s[i]);
            }else
            cout<<"Invalid Input!"<<endl;
            return;
        }
    }

    cout << "Not found." << endl;
}
