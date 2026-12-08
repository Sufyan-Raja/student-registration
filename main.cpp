#include <iostream>
#include <string>
#include <limits>
#include <iomanip>
using namespace std;

const int MAX_STUDENTS = 100;

struct Student {
    string name;
    string id;
    string department;
    double marks;
};

Student students[MAX_STUDENTS];
int studentCount = 0;

// Clears invalid input so the program can ask again.
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int getMenuChoice() {
    int choice;
    cout << "\nEnter your choice: ";
    while (!(cin >> choice)) {
        cout << "Invalid input. Enter a number: ";
        clearInput();
    }
    clearInput();
    return choice;
}

double getMarks() {
    double marks;
    cout << "Enter marks (0-100): ";
    while (!(cin >> marks) || marks < 0 || marks > 100) {
        cout << "Invalid marks. Enter a value from 0 to 100: ";
        clearInput();
    }
    clearInput();
    return marks;
}

int findStudentIndex(const string& searchID) {
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == searchID) {
            return i;
        }
    }
    return -1;
}

string calculateGrade(double marks) {
    if (marks >= 90) return "A+";
    else if (marks >= 80) return "A";
    else if (marks >= 70) return "B";
    else if (marks >= 60) return "C";
    else if (marks >= 50) return "D";
    else return "F";
}

void addStudent() {
    if (studentCount == MAX_STUDENTS) {
        cout << "\nStudent record limit reached.\n";
        return;
    }

    Student newStudent;

    cout << "\n--- Add Student ---\n";
    cout << "Enter student name: ";
    getline(cin, newStudent.name);

    cout << "Enter student ID: ";
    getline(cin, newStudent.id);

    if (findStudentIndex(newStudent.id) != -1) {
        cout << "This student ID already exists.\n";
        return;
    }

    cout << "Enter department: ";
    getline(cin, newStudent.department);

    newStudent.marks = getMarks();

    students[studentCount] = newStudent;
    studentCount++;

    cout << "Student added successfully.\n";
}

void displayStudents() {
    cout << "\n--- All Student Records ---\n";

    if (studentCount == 0) {
        cout << "No student records available.\n";
        return;
    }

    cout << left << setw(22) << "Name"
         << setw(15) << "Student ID"
         << setw(18) << "Department"
         << setw(10) << "Marks"
         << "Grade\n";
    cout << string(75, '-') << '\n';

    for (int i = 0; i < studentCount; i++) {
        cout << left << setw(22) << students[i].name
             << setw(15) << students[i].id
             << setw(18) << students[i].department
             << setw(10) << fixed << setprecision(2) << students[i].marks
             << calculateGrade(students[i].marks) << '\n';
    }
}

void searchStudent() {
    string searchID;
    cout << "\n--- Search Student ---\n";
    cout << "Enter student ID: ";
    getline(cin, searchID);

    int index = findStudentIndex(searchID);

    if (index == -1) {
        cout << "Student not found.\n";
    } else {
        cout << "\nStudent found:\n";
        cout << "Name: " << students[index].name << '\n';
        cout << "ID: " << students[index].id << '\n';
        cout << "Department: " << students[index].department << '\n';
        cout << "Marks: " << students[index].marks << '\n';
        cout << "Grade: " << calculateGrade(students[index].marks) << '\n';
    }
}

void updateStudent() {
    string searchID;
    cout << "\n--- Update Student ---\n";
    cout << "Enter the ID of the student to update: ";
    getline(cin, searchID);

    int index = findStudentIndex(searchID);

    if (index == -1) {
        cout << "Student not found.\n";
        return;
    }

    cout << "Enter new name: ";
    getline(cin, students[index].name);

    cout << "Enter new department: ";
    getline(cin, students[index].department);

    students[index].marks = getMarks();

    cout << "Student record updated successfully.\n";
}

void deleteStudent() {
    string searchID;
    cout << "\n--- Delete Student ---\n";
    cout << "Enter the ID of the student to delete: ";
    getline(cin, searchID);

    int index = findStudentIndex(searchID);

    if (index == -1) {
        cout << "Student not found.\n";
        return;
    }

    for (int i = index; i < studentCount - 1; i++) {
        students[i] = students[i + 1];
    }

    studentCount--;
    cout << "Student record deleted successfully.\n";
}

void viewResults() {
    cout << "\n--- Student Results ---\n";

    if (studentCount == 0) {
        cout << "No student results available.\n";
        return;
    }

    for (int i = 0; i < studentCount; i++) {
        cout << students[i].name << " (" << students[i].id << ")"
             << " | Marks: " << students[i].marks
             << " | Grade: " << calculateGrade(students[i].marks)
             << " | " << (students[i].marks >= 50 ? "Pass" : "Fail")
             << '\n';
    }
}

void showMenu() {
    cout << "\n========== STUDENT MANAGEMENT SYSTEM ==========\n";
    cout << "1. Add Student\n";
    cout << "2. Display All Students\n";
    cout << "3. Search Student\n";
    cout << "4. Update Student\n";
    cout << "5. Delete Student\n";
    cout << "6. View Results and Grades\n";
    cout << "0. Exit\n";
    cout << "================================================\n";
}

int main() {
    int choice;

    do {
        showMenu();
        choice = getMenuChoice();

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                displayStudents();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                updateStudent();
                break;
            case 5:
                deleteStudent();
                break;
            case 6:
                viewResults();
                break;
            case 0:
                cout << "\nThank you for using Student Management System.\n";
                break;
            default:
                cout << "\nInvalid choice. Please select a menu option.\n";
        }
    } while (choice != 0);

    return 0;
}
