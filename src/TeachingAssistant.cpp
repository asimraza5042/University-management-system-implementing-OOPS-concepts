#include "../include/TeachingAssistant.h"
#include <iostream>
using namespace std;

// ---- Default Constructor ----
TeachingAssistant::TeachingAssistant()
    : Student(), taID("TA000"), assignedCourse("None"),
      supervisingProf("None"), hourlyRate(0.0), hoursPerWeek(0) {
}

// ---- Parameterized Constructor ----
TeachingAssistant::TeachingAssistant(
    const string& name, int age, const string& cnic,
    const string& email, const string& phone,
    const string& studentID, const string& program,
    int semester, double gpa,
    const string& taID, const string& assignedCourse,
    const string& supervisingProf,
    double hourlyRate, int hoursPerWeek)
    : Student(name, age, cnic, email, phone, studentID, program, semester, gpa),
      taID(taID), assignedCourse(assignedCourse),
      supervisingProf(supervisingProf),
      hourlyRate(hourlyRate), hoursPerWeek(hoursPerWeek) {
}

// ---- Copy Constructor ----
TeachingAssistant::TeachingAssistant(const TeachingAssistant& other)
    : Student(other),
      taID(other.taID), assignedCourse(other.assignedCourse),
      supervisingProf(other.supervisingProf),
      hourlyRate(other.hourlyRate), hoursPerWeek(other.hoursPerWeek) {
}

// ---- Destructor ----
TeachingAssistant::~TeachingAssistant() {}

// ---- Setters ----
void TeachingAssistant::setTaID          (const string& id)   { taID           = id; }
void TeachingAssistant::setAssignedCourse(const string& c)    { assignedCourse = c;  }
void TeachingAssistant::setSupervisingProf(const string& p)   { supervisingProf= p;  }
void TeachingAssistant::setHourlyRate    (double rate)        { hourlyRate     = rate; }
void TeachingAssistant::setHoursPerWeek  (int hours)          { hoursPerWeek   = hours; }

// ---- Getters ----
string TeachingAssistant::getTaID()           const { return taID;           }
string TeachingAssistant::getAssignedCourse() const { return assignedCourse; }
string TeachingAssistant::getSupervisingProf()const { return supervisingProf;}
double TeachingAssistant::getHourlyRate()     const { return hourlyRate;     }
int    TeachingAssistant::getHoursPerWeek()   const { return hoursPerWeek;   }
double TeachingAssistant::getWeeklyEarnings() const { return hourlyRate * hoursPerWeek; }

// ---- displayInfo ----
void TeachingAssistant::displayInfo() const {
    cout << "\n====== TEACHING ASSISTANT INFO ======\n";
    Person::displayInfo();
    cout << "  Student ID       : " << getStudentID()     << "\n"
         << "  Program          : " << getProgram()       << "\n"
         << "  GPA              : " << getGpa()           << "/4.0\n"
         << "  TA ID            : " << taID               << "\n"
         << "  Assigned Course  : " << assignedCourse     << "\n"
         << "  Supervising Prof : " << supervisingProf    << "\n"
         << "  Hourly Rate      : PKR " << hourlyRate     << "\n"
         << "  Hours/Week       : " << hoursPerWeek       << "\n"
         << "  Weekly Earnings  : PKR " << getWeeklyEarnings() << "\n";
    cout << "=====================================\n";
}

// ---- getRole ----
string TeachingAssistant::getRole() const { return "Teaching Assistant"; }

// ---- conductSession() — overloaded version 1 ----
void TeachingAssistant::conductSession() {
    cout << "[TA] " << getName()
         << " conducted a session for " << assignedCourse << ".\n";
}

// ---- conductSession(duration) — overloaded version 2 ----
void TeachingAssistant::conductSession(int durationMinutes) {
    cout << "[TA] " << getName()
         << " conducted a " << durationMinutes
         << "-minute session for " << assignedCourse << ".\n";
}
