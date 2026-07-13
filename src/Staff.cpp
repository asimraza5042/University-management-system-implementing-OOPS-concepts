#include "../include/Staff.h"
#include <iostream>
using namespace std;

int Staff::totalStaff = 0;

// ---- Default Constructor ----
Staff::Staff()
    : Person(), staffID("ST000"), jobTitle("Unknown"),
      department("General"), salary(0.0), isFullTime(true) {
    totalStaff++;
}

// ---- Parameterized Constructor ----
Staff::Staff(const string& name, int age, const string& cnic,
             const string& email, const string& phone,
             const string& staffID, const string& jobTitle,
             const string& department, double salary, bool isFullTime)
    : Person(name, age, cnic, email, phone),
      staffID(staffID), jobTitle(jobTitle), department(department),
      salary(salary), isFullTime(isFullTime) {
    totalStaff++;
}

// ---- Copy Constructor ----
Staff::Staff(const Staff& other)
    : Person(other),
      staffID(other.staffID), jobTitle(other.jobTitle),
      department(other.department), salary(other.salary),
      isFullTime(other.isFullTime) {
    totalStaff++;
}

// ---- Destructor ----
Staff::~Staff() {
    totalStaff--;
}

// ---- Setters ----
void Staff::setStaffID   (const string& id)    { staffID    = id; }
void Staff::setJobTitle  (const string& title) { jobTitle   = title; }
void Staff::setDepartment(const string& dept)  { department = dept; }
void Staff::setSalary    (double sal)           { if (sal >= 0) salary = sal; }
void Staff::setFullTime  (bool ft)             { isFullTime = ft; }

// ---- Getters ----
string Staff::getStaffID()    const { return staffID;    }
string Staff::getJobTitle()   const { return jobTitle;   }
string Staff::getDepartment() const { return department; }
double Staff::getSalary()     const { return salary;     }
bool   Staff::isFullTimeStaff()const{ return isFullTime; }

// ---- Static ----
int Staff::getTotalStaff() { return totalStaff; }

// ---- displayInfo ----
void Staff::displayInfo() const {
    cout << "\n====== STAFF INFO ======\n";
    Person::displayInfo();
    cout << "  Staff ID   : " << staffID          << "\n"
         << "  Job Title  : " << jobTitle         << "\n"
         << "  Department : " << department       << "\n"
         << "  Salary     : PKR " << salary       << "/month\n"
         << "  Type       : " << (isFullTime ? "Full-Time" : "Part-Time") << "\n";
    cout << "========================\n";
}

// ---- getRole ----
string Staff::getRole() const { return "Staff"; }

// ---- logAttendance() — overloaded version 1 ----
void Staff::logAttendance() {
    cout << "[Attendance] " << getName()
         << " (" << staffID << ") checked in.\n";
}

// ---- logAttendance(notes) — overloaded version 2 ----
void Staff::logAttendance(const string& notes) {
    cout << "[Attendance] " << getName()
         << " (" << staffID << ") checked in. Notes: " << notes << "\n";
}
