#include "../include/Course.h"
#include <iostream>
using namespace std;

int Course::totalCourses = 0;

// ---- Default Constructor ----
Course::Course()
    : courseCode("C000"), courseName("Unknown"), instructor("TBD"),
      creditHours(3), maxCapacity(30), currentEnrollment(0),
      schedule("TBD"), room("TBD") {
    totalCourses++;
}

// ---- Parameterized Constructor ----
Course::Course(const string& code, const string& name,
               const string& instructor, int credits,
               int maxCapacity, const string& schedule,
               const string& room)
    : courseCode(code), courseName(name), instructor(instructor),
      creditHours(credits), maxCapacity(maxCapacity),
      currentEnrollment(0), schedule(schedule), room(room) {
    totalCourses++;
}

// ---- Copy Constructor ----
Course::Course(const Course& other)
    : courseCode(other.courseCode), courseName(other.courseName),
      instructor(other.instructor), creditHours(other.creditHours),
      maxCapacity(other.maxCapacity), currentEnrollment(other.currentEnrollment),
      schedule(other.schedule), room(other.room) {
    totalCourses++;
}

// ---- Destructor ----
Course::~Course() { totalCourses--; }

// ---- Setters ----
void Course::setCourseCode (const string& code) { courseCode = code; }
void Course::setCourseName (const string& name) { courseName = name; }
void Course::setInstructor (const string& inst) { instructor = inst; }
void Course::setCreditHours(int c)              { creditHours = c;   }
void Course::setMaxCapacity(int cap)            { maxCapacity = cap; }
void Course::setSchedule   (const string& s)   { schedule   = s;   }
void Course::setRoom       (const string& r)   { room       = r;   }

// ---- Getters ----
string Course::getCourseCode()        const { return courseCode;        }
string Course::getCourseName()        const { return courseName;        }
string Course::getInstructor()        const { return instructor;        }
int    Course::getCreditHours()       const { return creditHours;       }
int    Course::getMaxCapacity()       const { return maxCapacity;       }
int    Course::getCurrentEnrollment() const { return currentEnrollment; }
string Course::getSchedule()          const { return schedule;          }
string Course::getRoom()              const { return room;              }
bool   Course::isFull()               const { return currentEnrollment >= maxCapacity; }
int    Course::getAvailableSeats()    const { return maxCapacity - currentEnrollment; }

// ---- Enroll ----
bool Course::enrollStudent() {
    if (isFull()) {
        cout << "[Course: " << courseCode << "] Full. Cannot enroll more students.\n";
        return false;
    }
    currentEnrollment++;
    return true;
}

// ---- Drop ----
bool Course::dropStudent() {
    if (currentEnrollment <= 0) {
        cout << "[Course: " << courseCode << "] No students to drop.\n";
        return false;
    }
    currentEnrollment--;
    return true;
}

// ---- Static ----
int Course::getTotalCourses() { return totalCourses; }

// ---- displayInfo() — overloaded version 1 ----
void Course::displayInfo() const {
    cout << "[" << courseCode << "] " << courseName
         << " | " << creditHours << " cr | Instructor: " << instructor
         << " | Seats: " << currentEnrollment << "/" << maxCapacity << "\n";
}

// ---- displayInfo(full) — overloaded version 2 ----
void Course::displayInfo(bool full) const {
    if (full) {
        cout << "\n====== COURSE INFO ======\n"
             << "  Code       : " << courseCode       << "\n"
             << "  Name       : " << courseName       << "\n"
             << "  Instructor : " << instructor       << "\n"
             << "  Credits    : " << creditHours      << "\n"
             << "  Schedule   : " << schedule         << "\n"
             << "  Room       : " << room             << "\n"
             << "  Capacity   : " << currentEnrollment
                                  << "/" << maxCapacity   << "\n"
             << "  Available  : " << getAvailableSeats()  << " seats\n"
             << "=========================\n";
    } else {
        displayInfo();
    }
}

// ---- Operator== ----
bool Course::operator==(const Course& other) const {
    return courseCode == other.courseCode;
}

// ---- Operator< (by credit hours) ----
bool Course::operator<(const Course& other) const {
    return creditHours < other.creditHours;
}

// ---- Operator+ (combined course — merged credits) ----
Course Course::operator+(const Course& other) const {
    return Course(courseCode + "+" + other.courseCode,
                  courseName + " & " + other.courseName,
                  instructor,
                  creditHours + other.creditHours,
                  maxCapacity,
                  schedule,
                  room);
}

// ---- operator<< ----
ostream& operator<<(ostream& os, const Course& c) {
    os << "[" << c.courseCode << "] " << c.courseName
       << " (" << c.creditHours << " cr)";
    return os;
}
