#ifndef STUDENT_H
#define STUDENT_H

#include "Person.h"
#include <vector>
#include <string>
using namespace std;

// ============================================================
// CLASS: Student
// OOP Concepts: Single Inheritance, Function Overriding,
//               Encapsulation, Static Members
// ============================================================
class Student : public Person {
private:
    string        studentID;
    string        program;       // e.g. BSCS, BSEE
    int           semester;
    double        gpa;
    vector<string> enrolledCourses;

    static int totalStudents;   // Static count of students

public:
    // Default Constructor
    Student();

    // Parameterized Constructor
    Student(const string& name, int age, const string& cnic,
            const string& email, const string& phone,
            const string& studentID, const string& program,
            int semester, double gpa);

    // Copy Constructor
    Student(const Student& other);

    // Destructor
    ~Student() override;

    // Setters
    void setStudentID(const string& id);
    void setProgram  (const string& prog);
    void setSemester (int sem);
    void setGpa      (double gpa);

    // Getters
    string getStudentID()  const;
    string getProgram()    const;
    int    getSemester()   const;
    double getGpa()        const;
    const vector<string>& getEnrolledCourses() const { return enrolledCourses; }

    // Enroll/drop courses
    void   enrollCourse(const string& courseName);
    void   dropCourse  (const string& courseName);
    void   showCourses () const;

    // Static
    static int getTotalStudents();

    // Override virtual functions
    void   displayInfo() const override;
    string getRole()     const override;

    // Function overloading — promote with or without GPA threshold
    void promote();
    void promote(double minGpa);

    // Operator overloading — compare students by GPA
    bool operator>(const Student& other) const;
};

#endif
