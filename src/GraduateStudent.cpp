#include "../include/GraduateStudent.h"
#include <iostream>
using namespace std;

// ---- Default Constructor ----
GraduateStudent::GraduateStudent()
    : Student(), thesisTitle("TBD"), supervisorName("TBD"),
      researchArea("TBD"), isFunded(false), stipend(0.0) {
}

// ---- Parameterized Constructor ----
GraduateStudent::GraduateStudent(
    const string& name, int age, const string& cnic,
    const string& email, const string& phone,
    const string& studentID, const string& program,
    int semester, double gpa,
    const string& thesisTitle, const string& supervisor,
    const string& researchArea, bool funded, double stipend)
    : Student(name, age, cnic, email, phone, studentID, program, semester, gpa),
      thesisTitle(thesisTitle), supervisorName(supervisor),
      researchArea(researchArea), isFunded(funded), stipend(stipend) {
}

// ---- Copy Constructor ----
GraduateStudent::GraduateStudent(const GraduateStudent& other)
    : Student(other),
      thesisTitle(other.thesisTitle), supervisorName(other.supervisorName),
      researchArea(other.researchArea), isFunded(other.isFunded),
      stipend(other.stipend) {
}

// ---- Destructor ----
GraduateStudent::~GraduateStudent() {}

// ---- Setters ----
void GraduateStudent::setThesisTitle   (const string& t) { thesisTitle    = t; }
void GraduateStudent::setSupervisorName(const string& s) { supervisorName = s; }
void GraduateStudent::setResearchArea  (const string& a) { researchArea   = a; }
void GraduateStudent::setFunded        (bool f)          { isFunded       = f; }
void GraduateStudent::setStipend       (double s)        { stipend        = s; }

// ---- Getters ----
string GraduateStudent::getThesisTitle()    const { return thesisTitle;    }
string GraduateStudent::getSupervisorName() const { return supervisorName; }
string GraduateStudent::getResearchArea()   const { return researchArea;   }
bool   GraduateStudent::getIsFunded()       const { return isFunded;       }
double GraduateStudent::getStipend()        const { return stipend;        }

// ---- displayInfo ----
void GraduateStudent::displayInfo() const {
    cout << "\n====== GRADUATE STUDENT INFO ======\n";
    Person::displayInfo();
    cout << "  Student ID    : " << getStudentID()   << "\n"
         << "  Program       : " << getProgram()     << "\n"
         << "  Semester      : " << getSemester()    << "\n"
         << "  GPA           : " << getGpa()         << "/4.0\n"
         << "  Thesis        : " << thesisTitle      << "\n"
         << "  Supervisor    : " << supervisorName   << "\n"
         << "  Research Area : " << researchArea     << "\n"
         << "  Funded        : " << (isFunded ? "Yes" : "No") << "\n";
    if (isFunded)
        cout << "  Stipend       : PKR " << stipend << "/month\n";
    cout << "===================================\n";
}

// ---- getRole ----
string GraduateStudent::getRole() const { return "Graduate Student"; }

// ---- submitThesis() — overloaded version 1 ----
void GraduateStudent::submitThesis() {
    cout << "[Thesis] " << getName()
         << " submitted thesis: \"" << thesisTitle << "\".\n";
}

// ---- submitThesis(abstract) — overloaded version 2 ----
void GraduateStudent::submitThesis(const string& abstractText) {
    cout << "[Thesis] " << getName()
         << " submitted thesis: \"" << thesisTitle << "\"\n"
         << "  Abstract: " << abstractText << "\n";
}
