#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

// ─────────────────────────────────────────
//  Data Structures
// ─────────────────────────────────────────

struct Student {
    int    id;
    string name;
    float  cgpa;
    int    year;
    int    backlogs;
};

struct Company {
    string name;
    float  minCGPA;
    int    maxBacklogs;
    int    eligibleYear;
};

// ─────────────────────────────────────────
//  File Loaders
// ─────────────────────────────────────────

vector<Student> loadStudents(const string& filename) {
    ifstream file(filename);
    if (!file) {
        cerr << "Error: Cannot open '" << filename << "'\n";
        return {};
    }

    vector<Student> students;
    Student s;
    while (file >> s.id >> s.name >> s.cgpa >> s.year >> s.backlogs) {
        students.push_back(s);
    }

    cout << "Loaded " << students.size() << " student(s).\n";
    return students;
}

vector<Company> loadCompanies(const string& filename) {
    ifstream file(filename);
    if (!file) {
        cerr << "Error: Cannot open '" << filename << "'\n";
        return {};
    }

    vector<Company> companies;
    Company c;
    while (file >> c.name >> c.minCGPA >> c.maxBacklogs >> c.eligibleYear) {
        companies.push_back(c);
    }

    cout << "Loaded " << companies.size() << " company/companies.\n";
    return companies;
}

// ─────────────────────────────────────────
//  Eligibility Filter
// ─────────────────────────────────────────

vector<Student> getEligibleStudents(const vector<Student>& students,
                                     const Company& company) {
    vector<Student> eligible;

    for (const auto& s : students) {
        bool meetsGPA     = s.cgpa    >= company.minCGPA;
        bool meetsBacklog = s.backlogs <= company.maxBacklogs;
        bool meetsYear    = s.year    == company.eligibleYear;

        if (meetsGPA && meetsBacklog && meetsYear) {
            eligible.push_back(s);
        }
    }

    // Sort by CGPA descending
    sort(eligible.begin(), eligible.end(),
         [](const Student& a, const Student& b) {
             return a.cgpa > b.cgpa;
         });

    return eligible;
}

// ─────────────────────────────────────────
//  Display Results
// ─────────────────────────────────────────

void printResults(const Company& company, const vector<Student>& eligible) {
    cout << "\n╔══════════════════════════════════════╗\n";
    cout << "  Company : " << company.name        << "\n";
    cout << "  Min CGPA: " << company.minCGPA     << "\n";
    cout << "  Max Backlogs: " << company.maxBacklogs << "\n";
    cout << "  Year   : " << company.eligibleYear  << "\n";
    cout << "╚══════════════════════════════════════╝\n";

    if (eligible.empty()) {
        cout << "  No eligible students found.\n";
        return;
    }

    cout << "  Rank  Name                CGPA\n";
    cout << "  ----  ------------------  ----\n";

    int rank = 1;
    for (const auto& s : eligible) {
        cout << "  " << rank++ << ".    "
             << s.name << "\t\t" << s.cgpa << "\n";
    }
}

// ─────────────────────────────────────────
//  Main
// ─────────────────────────────────────────

int main() {
    const string STUDENT_FILE = "students.txt";
    const string COMPANY_FILE = "companies.txt";

    vector<Student> students  = loadStudents(STUDENT_FILE);
    vector<Company> companies = loadCompanies(COMPANY_FILE);

    if (students.empty() || companies.empty()) {
        cerr << "No data to process. Exiting.\n";
        return 1;
    }

    for (const auto& company : companies) {
        vector<Student> eligible = getEligibleStudents(students, company);
        printResults(company, eligible);
    }

    return 0;
}
