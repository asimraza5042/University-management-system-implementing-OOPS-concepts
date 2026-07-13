#include "../include/Faculty.h"
#include <iostream>
#include <algorithm>
using namespace std;

int Faculty::totalFaculty = 0;

// ---- Default Constructor ----
Faculty::Faculty()
    : Person(), facultyID("F000"), department("Unknown"),
      designation("Lecturer"), salary(0.0) {
    totalFaculty++;
}

// ---- Parameterized Constructor ----
Faculty::Faculty(const string& name, int age, const string& cnic,
                 const string& email, const string& phone,
                 const string& facultyID, const string& department,
                 const string& designation, double salary)
    : Person(name, age, cnic, email, phone),
      facultyID(facultyID), department(department),
      designation(designation), salary(salary) {
    totalFaculty++;
}

// ---- Copy Constructor ----
Faculty::Faculty(const Faculty& other)
    : Person(other),
      facultyID(other.facultyID), department(other.department),
      designation(other.designation), salary(other.salary),
      teachingCourses(other.teachingCourses) {
    totalFaculty++;
}

// ---- Destructor ----
Faculty::~Faculty() {
    totalFaculty--;
}

// ---- Setters ----
void Faculty::setFacultyID   (const string& id)    { facultyID    = id; }
void Faculty::setDepartment  (const string& dept)  { department   = dept; }
void Faculty::setDesignation (const string& desig) { designation  = desig; }
void Faculty::setSalary      (double sal)           { if (sal >= 0) salary = sal; }

// ---- Getters ----
string Faculty::getFacultyID()   const { return facultyID;   }
string Faculty::getDepartment()  const { return department;  }
string Faculty::getDesignation() const { return designation; }
double Faculty::getSalary()      const { return salary;      }

// ---- Assign course ----
void Faculty::assignCourse(const string& course) {
    auto it = find(teachingCourses.begin(), teachingCourses.end(), course);
    if (it == teachingCourses.end()) {
        teachingCourses.push_back(course);
        cout << "[Faculty] " << getName() << " assigned to teach: " << course << ".\n";
    } else {
        cout << "[Faculty] " << getName() << " already teaches " << course << ".\n";
    }
}

// ---- Remove course ----
void Faculty::removeCourse(const string& course) {
    auto it = find(teachingCourses.begin(), teachingCourses.end(), course);
    if (it != teachingCourses.end()) {
        teachingCourses.erase(it);
        cout << "[Faculty] " << course << " removed from " << getName() << "'s load.\n";
    }
}

// ---- Show courses ----
void Faculty::showCourses() const {
    cout << "  Teaching Load for " << getName() << ":\n";
    if (teachingCourses.empty()) {
        cout << "    (No courses assigned)\n";
    } else {
        for (const string& c : teachingCourses)
            cout << "    - " << c << "\n";
    }
}

// ---- Static ----
int Faculty::getTotalFaculty() { return totalFaculty; }

// ---- displayInfo ----
void Faculty::displayInfo() const {
    cout << "\n====== FACULTY INFO ======\n";
    Person::displayInfo();
    cout << "  Faculty ID  : " << facultyID   << "\n"
         << "  Department  : " << department  << "\n"
         << "  Designation : " << designation << "\n"
         << "  Salary      : PKR " << salary  << "/month\n";
    showCourses();
    cout << "==========================\n";
}

// ---- getRole ----
string Faculty::getRole() const { return "Faculty"; }

// ---- giveRaise(amount) — overloaded version 1 ----
void Faculty::giveRaise(double amount) {
    salary += amount;
    cout << "[Faculty] " << getName()
         << "'s salary increased by PKR " << amount
         << ". New salary: PKR " << salary << ".\n";
}

// ---- giveRaise(percent, true) — overloaded version 2 ----
void Faculty::giveRaise(double percent, bool isPercentage) {
    if (isPercentage) {
        double increment = salary * (percent / 100.0);
        salary += increment;
        cout << "[Faculty] " << getName()
             << "'s salary raised by " << percent << "%. New salary: PKR "
             << salary << ".\n";
    } else {
        giveRaise(percent);   // fallback to flat amount
    }
}

// ---- Operator> (by salary) ----
bool Faculty::operator>(const Faculty& other) const {
    return salary > other.salary;
}
