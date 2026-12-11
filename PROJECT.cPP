// Student Management System
// Features: Add, View, Search, Update, Delete students.
// Data is saved to "students.txt" so it is still there next time you run the program.

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

// A Student record
struct Student {
    int id;
    string name;
    int age;
    double cgpa;
};

vector<Student> students;            // all students are kept in this list
const string FILE_NAME = "students.txt";

// ---------- Helper functions ----------

// Clears bad input so the program doesn't get stuck
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Reads a number safely (keeps asking until the user types a valid number)
template <typename T>
T readNumber(const string& prompt) {
    T value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            clearInput();
            return value;
        }
        if (cin.eof()) exit(0);
        cout << "Invalid input, please enter a number.\n";
        clearInput();
    }
}

// Returns the position of a student in the list, or -1 if not found
int findStudent(int id) {
    for (int i = 0; i < (int)students.size(); i++)
        if (students[i].id == id) return i;
    return -1;
}

// ---------- File saving and loading ----------

void saveToFile() {
    ofstream file(FILE_NAME);
    for (const Student& s : students)
        file << s.id << "\n" << s.name << "\n" << s.age << "\n" << s.cgpa << "\n";
}

void loadFromFile() {
    ifstream file(FILE_NAME);
    Student s;
    while (file >> s.id) {
        file.ignore();               // skip the newline after the id
        getline(file, s.name);
        file >> s.age >> s.cgpa;
        students.push_back(s);
    }
}

// ---------- Main features ----------

void addStudent() {
    Student s;
    s.id = readNumber<int>("Enter ID: ");
    if (findStudent(s.id) != -1) {
        cout << "A student with this ID already exists!\n";
        return;
    }
    cout << "Enter name: ";
    getline(cin, s.name);
    s.age = readNumber<int>("Enter age: ");
    s.cgpa = readNumber<double>("Enter CGPA: ");

    students.push_back(s);
    saveToFile();
    cout << "Student added successfully!\n";
}

void printHeader() {
    cout << left << setw(8) << "ID" << setw(22) << "Name"
         << setw(6) << "Age" << "CGPA\n";
    cout << string(42, '-') << "\n";
}

void printStudent(const Student& s) {
    cout << left << setw(8) << s.id << setw(22) << s.name
         << setw(6) << s.age << fixed << setprecision(2) << s.cgpa << "\n";
}

void viewAll() {
    if (students.empty()) {
        cout << "No students found.\n";
        return;
    }
    printHeader();
    for (const Student& s : students)
        printStudent(s);
    cout << "Total students: " << students.size() << "\n";
}

void searchStudent() {
    int id = readNumber<int>("Enter ID to search: ");
    int i = findStudent(id);
    if (i == -1) {
        cout << "Student not found.\n";
        return;
    }
    printHeader();
    printStudent(students[i]);
}

void updateStudent() {
    int id = readNumber<int>("Enter ID to update: ");
    int i = findStudent(id);
    if (i == -1) {
        cout << "Student not found.\n";
        return;
    }
    cout << "Enter new name: ";
    getline(cin, students[i].name);
    students[i].age = readNumber<int>("Enter new age: ");
    students[i].cgpa = readNumber<double>("Enter new CGPA: ");
    saveToFile();
    cout << "Student updated successfully!\n";
}

void deleteStudent() {
    int id = readNumber<int>("Enter ID to delete: ");
    int i = findStudent(id);
    if (i == -1) {
        cout << "Student not found.\n";
        return;
    }
    students.erase(students.begin() + i);
    saveToFile();
    cout << "Student deleted successfully!\n";
}

// ---------- Menu ----------

int main() {
    loadFromFile();

    while (true) {
        cout << "\n===== STUDENT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Student\n";
        cout << "2. View All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";

        int choice = readNumber<int>("Enter your choice: ");
        cout << "\n";

        switch (choice) {
            case 1: addStudent();    break;
            case 2: viewAll();       break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: cout << "Goodbye!\n"; return 0;
            default: cout << "Invalid choice, try again.\n";
        }
    }
}
