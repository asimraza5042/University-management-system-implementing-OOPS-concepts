#include "../include/Department.h"
#include <iostream>
#include <algorithm>
using namespace std;

int Department::totalDepartments = 0;

// ---- Default Constructor ----
Department::Department()
    : deptName("Unknown"), deptCode("UNK"),
      hodName("TBD"), established(2000) {
    totalDepartments++;
}

// ---- Parameterized Constructor ----
Department::Department(const string& deptName, const string& deptCode,
                       const string& hodName, int established)
    : deptName(deptName), deptCode(deptCode),
      hodName(hodName), established(established) {
    totalDepartments++;
}

// ---- Copy Constructor ----
Department::Department(const Department& other)
    : deptName(other.deptName), deptCode(other.deptCode),
      hodName(other.hodName), established(other.established),
      facultyIDs(other.facultyIDs), courseOffered(other.courseOffered) {
    totalDepartments++;
}

// ---- Destructor ----
Department::~Department() {
    totalDepartments--;
}

// ---- Setters ----
void Department::setDeptName   (const string& name) { deptName    = name; }
void Department::setDeptCode   (const string& code) { deptCode    = code; }
void Department::setHodName    (const string& hod)  { hodName     = hod;  }
void Department::setEstablished(int year)            { established = year; }

// ---- Getters ----
string Department::getDeptName()    const { return deptName;    }
string Department::getDeptCode()    const { return deptCode;    }
string Department::getHodName()     const { return hodName;     }
int    Department::getEstablished() const { return established; }
int    Department::getFacultyCount()const { return (int)facultyIDs.size();    }
int    Department::getCourseCount() const { return (int)courseOffered.size(); }

// ---- Faculty management ----
void Department::addFaculty(const string& facultyID) {
    facultyIDs.push_back(facultyID);
    cout << "[Dept: " << deptCode << "] Faculty " << facultyID << " added.\n";
}

void Department::removeFaculty(const string& facultyID) {
    auto it = find(facultyIDs.begin(), facultyIDs.end(), facultyID);
    if (it != facultyIDs.end()) {
        facultyIDs.erase(it);
        cout << "[Dept: " << deptCode << "] Faculty " << facultyID << " removed.\n";
    }
}

void Department::addCourse(const string& courseName) {
    courseOffered.push_back(courseName);
}

void Department::showCourses() const {
    cout << "  Courses offered by " << deptName << ":\n";
    for (const string& c : courseOffered)
        cout << "    - " << c << "\n";
}

void Department::showFaculty() const {
    cout << "  Faculty in " << deptName << ":\n";
    for (const string& f : facultyIDs)
        cout << "    - " << f << "\n";
}

// ---- Static ----
int Department::getTotalDepartments() { return totalDepartments; }

// ---- generateReport (implements Reportable interface) ----
void Department::generateReport() const {
    cout << "\n========== DEPARTMENT REPORT ==========\n";
    cout << "  Department  : " << deptName    << "\n"
         << "  Code        : " << deptCode    << "\n"
         << "  HOD         : " << hodName     << "\n"
         << "  Established : " << established << "\n"
         << "  Faculty     : " << getFacultyCount() << "\n"
         << "  Courses     : " << getCourseCount()  << "\n";
    showCourses();
    showFaculty();
    cout << "=======================================\n";
}

// ---- display() — overloaded version 1 ----
void Department::display() const {
    cout << "[" << deptCode << "] " << deptName
         << " | HOD: " << hodName
         << " | Faculty: " << getFacultyCount()
         << " | Courses: " << getCourseCount() << "\n";
}

// ---- display(detailed) — overloaded version 2 ----
void Department::display(bool detailed) const {
    if (detailed) generateReport();
    else          display();
}

// ---- Operator> (by faculty count) ----
bool Department::operator>(const Department& other) const {
    return facultyIDs.size() > other.facultyIDs.size();
}

// ---- Operator+ (merge courses) ----
Department Department::operator+(const Department& other) const {
    Department merged(deptName + " & " + other.deptName,
                      deptCode + "_" + other.deptCode,
                      hodName, established);
    for (const string& c : courseOffered)       merged.addCourse(c);
    for (const string& c : other.courseOffered) merged.addCourse(c);
    return merged;
}
