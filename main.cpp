#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
using namespace std;

struct Student {
    int id;
    string name;
    float cgpa;
    int year;
    int backlogs;
};

struct Company {
    string name;
    float minCGPA;
    int maxBacklogs;
    int eligibleYear;
};

int main() {
    ifstream studentFile("students.txt");
    ifstream companyFile("companies.txt");

    if (!studentFile || !companyFile) {
        cout << "Error opening file\n";
        return 0;
    }

    vector<Student> students;
    Student s;
    while (studentFile >> s.id >> s.name >> s.cgpa >> s.year >> s.backlogs) {
        students.push_back(s);
    }

    vector<Company> companies;
    Company c;
    while (companyFile >> c.name >> c.minCGPA >> c.maxBacklogs >> c.eligibleYear) {
        companies.push_back(c);
    }

    for (auto &company : companies) {
        vector<Student> eligible;

        for (auto &stu : students) {
            if (stu.cgpa >= company.minCGPA &&
                stu.backlogs <= company.maxBacklogs &&
                stu.year == company.eligibleYear) {
                eligible.push_back(stu);
            }
        }

        sort(eligible.begin(), eligible.end(),
             [](Student a, Student b) {
                 return a.cgpa > b.cgpa;
             });

        cout << "\nEligible Students for " << company.name << ":\n";
        if (eligible.empty()) {
            cout << "No eligible students\n";
        } else {
            for (auto &e : eligible) {
                cout << e.name << " - CGPA: " << e.cgpa << endl;
            }
        }
    }

    return 0;
}
