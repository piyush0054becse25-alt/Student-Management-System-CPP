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
    while(getfile,name)
    }

    file.close();
    return count;
}