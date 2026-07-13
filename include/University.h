#ifndef UNIVERSITY_H
#define UNIVERSITY_H

#include "Student.h"
#include "Faculty.h"
#include "Staff.h"
#include "GraduateStudent.h"
#include "TeachingAssistant.h"
#include "Department.h"
#include "Course.h"
#include "Templates.h"
#include <vector>
#include <string>
using namespace std;

// ============================================================
// CLASS: University
// OOP Concepts: Composition, Static Members, Encapsulation,
//               Function Overloading, Const functions,
//               Templates usage
// ============================================================
class University {
private:
    string       uniName;
    string       location;
    int          foundedYear;
    static int   totalUniversities;

    // Composed objects stored as vectors
    vector<Student*>           students;
    vector<Faculty*>           faculty;
    vector<Staff*>             staff;
    vector<GraduateStudent*>   gradStudents;
    vector<TeachingAssistant*> teachingAssistants;
    vector<Department>         departments;
    vector<Course>             courses;

public:
    // Constructors
    University();
    University(const string& name, const string& location, int year);
    University(const University& other) = delete;    // No copy of university
    ~University();

    // Setters
    void setName    (const string& name);
    void setLocation(const string& loc);

    // Getters (const)
    string getName()       const;
    string getLocation()   const;
    int    getFoundedYear()const;

    // ---- Student Management ----
    void addStudent         (Student* s);
    void addGradStudent     (GraduateStudent* gs);
    void addTeachingAssistant(TeachingAssistant* ta);
    void removeStudent      (const string& id);
    void displayAllStudents ()                      const;
    Student* findStudent    (const string& id)      const;

    // ---- Faculty Management ----
    void addFaculty    (Faculty* f);
    void removeFaculty (const string& id);
    void displayAllFaculty()                        const;
    Faculty* findFaculty(const string& id)          const;

    // ---- Staff Management ----
    void addStaff    (Staff* s);
    void displayAllStaff()                          const;

    // ---- Department Management ----
    void addDepartment    (const Department& d);
    void displayDepartments()                       const;

    // ---- Course Management ----
    void addCourse    (const Course& c);
    void displayCourses()                           const;
    Course* findCourse(const string& code);

    // ---- Reports (using templates) ----
    void showGpaStatistics() const;
    void showSalaryStats()   const;

    // ---- File Handling & Serialization ----
    bool saveToFile(const string& filename) const;
    bool loadFromFile(const string& filename);
    void clearData();

    // ---- Overloaded display ----
    void displaySummary()             const;
    void displaySummary(bool detailed)const;

    // Static
    static int getTotalUniversities();

    // Operator overloading — merge two universities' departments
    University& operator+=(const Department& dept);
};

#endif
