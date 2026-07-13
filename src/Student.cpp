#include "../include/Student.h"
#include <iostream>
#include <algorithm>
using namespace std;

int Student::totalStudents = 0;

// ---- Default Constructor ----
Student::Student()
    : Person(), studentID("S000"), program("Unknown"),
      semester(1), gpa(0.0) {
    totalStudents++;
}

// ---- Parameterized Constructor ----
Student::Student(const string& name, int age, const string& cnic,
                 const string& email, const string& phone,
                 const string& studentID, const string& program,
                 int semester, double gpa)
    : Person(name, age, cnic, email, phone),
      studentID(studentID), program(program),
      semester(semester), gpa(gpa) {
    totalStudents++;
}

// ---- Copy Constructor ----
Student::Student(const Student& other)
    : Person(other),
      studentID(other.studentID), program(other.program),
      semester(other.semester), gpa(other.gpa),
      enrolledCourses(other.enrolledCourses) {
    totalStudents++;
}

// ---- Destructor ----
Student::~Student() {
    totalStudents--;
}

// ---- Setters ----
void Student::setStudentID(const string& id)   { studentID = id; }
void Student::setProgram  (const string& prog) { program   = prog; }
void Student::setSemester (int sem)            { semester  = sem; }
void Student::setGpa      (double g)           { gpa = (g >= 0 && g <= 4.0) ? g : gpa; }

// ---- Getters ----
string Student::getStudentID() const { return studentID; }
string Student::getProgram()   const { return program;   }
int    Student::getSemester()  const { return semester;  }
double Student::getGpa()       const { return gpa;       }

// ---- Enroll course ----
void Student::enrollCourse(const string& courseName) {
    auto it = find(enrolledCourses.begin(), enrolledCourses.end(), courseName);
    if (it != enrolledCourses.end()) {
        cout << "[Student] " << getName() << " already enrolled in " << courseName << ".\n";
    } else {
        enrolledCourses.push_back(courseName);
        cout << "[Student] " << getName() << " enrolled in " << courseName << ".\n";
    }
}

// ---- Drop course ----
void Student::dropCourse(const string& courseName) {
    auto it = find(enrolledCourses.begin(), enrolledCourses.end(), courseName);
    if (it != enrolledCourses.end()) {
        enrolledCourses.erase(it);
        cout << "[Student] " << getName() << " dropped " << courseName << ".\n";
    } else {
        cout << "[Student] " << getName() << " is not enrolled in " << courseName << ".\n";
    }
}

// ---- Show courses ----
void Student::showCourses() const {
    cout << "  Enrolled Courses for " << getName() << ":\n";
    if (enrolledCourses.empty()) {
        cout << "    (No courses enrolled)\n";
    } else {
        for (const string& c : enrolledCourses)
            cout << "    - " << c << "\n";
    }
}

// ---- Static ----
int Student::getTotalStudents() { return totalStudents; }

// ---- displayInfo (overrides Person) ----
void Student::displayInfo() const {
    cout << "\n====== STUDENT INFO ======\n";
    Person::displayInfo();    // Call base class display
    cout << "  Student ID: " << studentID << "\n"
         << "  Program   : " << program   << "\n"
         << "  Semester  : " << semester  << "\n"
         << "  GPA       : " << gpa       << "/4.0\n";
    showCourses();
    cout << "==========================\n";
}

// ---- getRole (pure virtual implementation) ----
string Student::getRole() const { return "Student"; }

// ---- promote() — overloaded version 1 ----
void Student::promote() {
    semester++;
    cout << "[Student] " << getName() << " promoted to Semester " << semester << ".\n";
}

// ---- promote(minGpa) — overloaded version 2 ----
void Student::promote(double minGpa) {
    if (gpa >= minGpa) {
        semester++;
        cout << "[Student] " << getName()
             << " promoted to Semester " << semester
             << " (GPA: " << gpa << " >= " << minGpa << ").\n";
    } else {
        cout << "[Student] " << getName()
             << " NOT promoted. GPA " << gpa
             << " is below required " << minGpa << ".\n";
    }
}

// ---- Operator> (compare by GPA) ----
bool Student::operator>(const Student& other) const {
    return gpa > other.gpa;
}
