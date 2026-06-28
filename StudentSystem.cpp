#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <vector>

using namespace std;

class Student {
public:
    int id;
    string name;
    int age;
    string course;

    // Helper to format student information for file writing
    void writeToFile(ofstream& out) const {
        out << id << "," << name << "," << age << "," << course << "\n";
    }

    // Helper to read data from a parsed line
    static Student fromCSV(int sId, const string& sName, int sAge, const string& sCourse) {
        Student s;
        s.id = sId;
        s.name = sName;
        s.age = sAge;
        s.course = sCourse;
        return s;
    }
};

const string FILE_NAME = "students.txt";

// Helper function to split string by commas
vector<string> split(const string& str, char delimiter) {
    vector<string> tokens;
    string token;
    size_t start = 0;
    size_t end = str.find(delimiter);
    while (end != string::npos) {
        tokens.push_back(str.substr(start, end - start));
        start = end + 1;
        end = str.find(delimiter, start);
    }
    tokens.push_back(str.substr(start));
    return tokens;
}

// 1. Add Student Record
void addStudent() {
    ofstream outFile(FILE_NAME, ios::app);
    if (!outFile) {
        cout << "\nERROR OPENING STORAGE FILE!\n";
        return;
    }

    Student s;
    cout << "\nENTER STUDENT ID: ";
    cin >> s.id;
    cin.ignore(); // Clear buffer
    cout << "ENTER STUDENT NAME: ";
    getline(cin, s.name);
    cout << "ENTER AGE: ";
    cin >> s.age;
    cin.ignore();
    cout << "ENTER COURSE: ";
    getline(cin, s.course);

    s.writeToFile(outFile);
    outFile.close();
    cout << "\nRECORD ADDED SUCCESSFULLY!\n";
}

// 2. Display All Student Records
void displayAllStudents() {
    ifstream inFile(FILE_NAME);
    if (!inFile) {
        cout << "\nNO RECORDS FOUND OR FILE MISSING.\n";
        return;
    }

    string line;
    cout << "\n" << setw(10) << "ID" << setw(25) << "NAME" << setw(10) << "AGE" << setw(20) << "COURSE" << "\n";
    cout << string(65, '-') << "\n";

    while (getline(inFile, line)) {
        if (line.empty()) continue;
        vector<string> tokens = split(line, ',');
        if (tokens.size() == 4) {
            cout << setw(10) << tokens[0]
                 << setw(25) << tokens[1]
                 << setw(10) << tokens[2]
                 << setw(20) << tokens[3] << "\n";
        }
    }
    inFile.close();
}

// 3. Update Student Record
void updateStudent() {
    ifstream inFile(FILE_NAME);
    if (!inFile) {
        cout << "\nNO RECORDS AVAILABLE TO UPDATE.\n";
        return;
    }

    int targetId;
    cout << "\nENTER STUDENT ID TO UPDATE: ";
    cin >> targetId;

    vector<Student> studentList;
    string line;
    bool found = false;

    while (getline(inFile, line)) {
        if (line.empty()) continue;
        vector<string> tokens = split(line, ',');
        if (tokens.size() == 4) {
            int currentId = stoi(tokens[0]);
            if (currentId == targetId) {
                found = true;
                Student s;
                s.id = currentId;
                cin.ignore();
                cout << "ENTER NEW NAME: ";
                getline(cin, s.name);
                cout << "ENTER NEW AGE: ";
                cin >> s.age;
                cin.ignore();
                cout << "ENTER NEW COURSE: ";
                getline(cin, s.course);
                studentList.push_back(s);
            } else {
                studentList.push_back(Student::fromCSV(currentId, tokens[1], stoi(tokens[2]), tokens[3]));
            }
        }
    }
    inFile.close();

    if (!found) {
        cout << "\nSTUDENT RECORD WITH ID " << targetId << " NOT FOUND.\n";
        return;
    }

    // Rewrite data back to file
    ofstream outFile(FILE_NAME, ios::trunc);
    for (const auto& s : studentList) {
        s.writeToFile(outFile);
    }
    outFile.close();
    cout << "\nRECORD UPDATED SUCCESSFULLY!\n";
}

// 4. Delete Student Record
void deleteStudent() {
    ifstream inFile(FILE_NAME);
    if (!inFile) {
        cout << "\nNO RECORDS AVAILABLE TO DELETE.\n";
        return;
    }

    int targetId;
    cout << "\nENTER STUDENT ID TO DELETE: ";
    cin >> targetId;

    vector<Student> studentList;
    string line;
    bool found = false;

    while (getline(inFile, line)) {
        if (line.empty()) continue;
        vector<string> tokens = split(line, ',');
        if (tokens.size() == 4) {
            int currentId = stoi(tokens[0]);
            if (currentId == targetId) {
                found = true; // Skip adding this item
            } else {
                studentList.push_back(Student::fromCSV(currentId, tokens[1], stoi(tokens[2]), tokens[3]));
            }
        }
    }
    inFile.close();

    if (!found) {
        cout << "\nSTUDENT RECORD WITH ID " << targetId << " NOT FOUND.\n";
        return;
    }

    // Rewrite modified stream back to file
    ofstream outFile(FILE_NAME, ios::trunc);
    for (const auto& s : studentList) {
        s.writeToFile(outFile);
    }
    outFile.close();
    cout << "\nRECORD DELETED SUCCESSFULLY!\n";
}

// Main Execution Application
int main() {
    int choice;
    do {
        cout << "\n=== STUDENT MANAGEMENT SYSTEM ===";
        cout << "\n1. ADD STUDENT RECORD";
        cout << "\n2. DISPLAY ALL STUDENT RECORDS";
        cout << "\n3. UPDATE STUDENT RECORD";
        cout << "\n4. DELETE STUDENT RECORD";
        
        // --- MANUALLY WRITTEN LAB WORK NOTES ---
        // start of main loop for our console managment app
        // print out the last few options to complete the visual dashboard layout
        cout << "\n5. EXIT APPLICATION";
        cout << "\nENTER YOUR SELECTION (1-5): ";
        // user enters their target numeric seletion here
        cin >> choice;
        // checking selection to call functions or run the exiting routine

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayAllStudents(); break;
            case 3: updateStudent(); break;
            case 4: deleteStudent(); break;
            case 5: cout << "\nEXITING SYSTEM. GOODBYE!\n"; break;
            default: cout << "\nINVALID SELECTION! PLEASE ENTER A NUMBER BETWEEN 1 AND 5.\n";
        }
    } while (choice != 5);

    return 0;
}
