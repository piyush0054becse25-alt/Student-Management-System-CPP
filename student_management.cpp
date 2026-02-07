#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Student {
    int roll;
    string name;
    int age;
};

void saveToFile(Student s[], int count) {
    ofstream file("students.txt");

    for (int i = 0; i < count; i++) {
        file << s[i].roll << "," 
             << s[i].name << "," 
             << s[i].age << "\n";
    }

    file.close();
    cout << "\nData saved to students.txt";
}

int loadFromFile(Student s[]) {
    ifstream file("students.txt");
    int count = 0;

    if (!file) {
        return 0;   // no file exists yet
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) break;

        int pos1 = line.find(',');          
        int pos2 = line.find(',', pos1 + 1);

        s[count].roll = stoi(line.substr(0, pos1));
        s[count].name = line.substr(pos1 + 1, pos2 - pos1 - 1);
        s[count].age  = stoi(line.substr(pos2 + 1));

        count++;
    }

    file.close();
    return count;
}

int main() {
    Student s[100];
    int count = loadFromFile(s);   // Load previous data
    int choice;

    do {
        cout << "\n\n--- Student Management System ---";
        cout << "\n1. Add Student";
        cout << "\n2. Display Students";
        cout << "\n3. Search Student";
        cout << "\n4. Delete Student";
        cout << "\n5. Save & Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Enter Roll: ";
            cin >> s[count].roll;

            cout << "Enter Name: ";
            cin >> s[count].name;

            cout << "Enter Age: ";
            cin >> s[count].age;

            count++;
            cout << "Student added successfully!";
        }

        else if (choice == 2) {
            if (count == 0) {
                cout << "No students to display.";
            } else {
                for (int i = 0; i < count; i++) {
                    cout << "\nRoll: " << s[i].roll
                         << " Name: " << s[i].name
                         << " Age: " << s[i].age;
                }
            }
        }

        else if (choice == 3) {
            int searchRoll;
            cout << "Enter roll number to search: ";
            cin >> searchRoll;

            bool found = false;
            for (int i = 0; i < count; i++) {
                if (s[i].roll == searchRoll) {
                    cout << "\nStudent Found:";
                    cout << "\nRoll: " << s[i].roll
                         << " Name: " << s[i].name
                         << " Age: " << s[i].age;
                    found = true;
                    break;
                }
            }

            if (!found) {
                cout << "Student not found.";
            }
        }

        else if (choice == 4) {
            int deleteRoll;
            cout << "Enter roll number to delete: ";
            cin >> deleteRoll;

            bool found = false;
            for (int i = 0; i < count; i++) {
                if (s[i].roll == deleteRoll) {
                    for (int j = i; j < count - 1; j++) {
                        s[j] = s[j + 1];
                    }
                    count--;
                    found = true;
                    cout << "Student deleted successfully.";
                    break;
                }
            }

            if (!found) {
                cout << "Student not found.";
            }
        }

    } while (choice != 5);

    saveToFile(s, count);
    return 0;
}
