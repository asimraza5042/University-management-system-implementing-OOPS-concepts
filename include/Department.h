#ifndef DEPARTMENT_H
#define DEPARTMENT_H

#include <string>
#include <vector>
#include <iostream>
using namespace std;

// ============================================================
// ABSTRACT CLASS: Payable  (acts as an Interface)
// OOP Concepts: Abstract Class, Pure Virtual Functions
// ============================================================
class Payable {
public:
    virtual double calculatePay()   const = 0;   // Pure virtual
    virtual void   processPayment()        = 0;  // Pure virtual
    virtual ~Payable() {}
};

// ============================================================
// ABSTRACT CLASS: Reportable  (another Interface)
// OOP Concepts: Abstract Class, Pure Virtual Functions
// ============================================================
class Reportable {
public:
    virtual void generateReport() const = 0;   // Pure virtual
    virtual ~Reportable() {}
};

// ============================================================
// CLASS: Department
// OOP Concepts: Encapsulation, Static Members, Composition,
//               Const functions, Operator Overloading
// ============================================================
class Department : public Reportable {
private:
    string        deptName;
    string        deptCode;
    string        hodName;    // Head of Department
    int           established;
    vector<string> facultyIDs;
    vector<string> courseOffered;

    static int totalDepartments;

public:
    // Default Constructor
    Department();

    // Parameterized Constructor
    Department(const string& deptName, const string& deptCode,
               const string& hodName, int established);

    // Copy Constructor
    Department(const Department& other);

    // Destructor
    ~Department();

    // Setters
    void setDeptName   (const string& name);
    void setDeptCode   (const string& code);
    void setHodName    (const string& hod);
    void setEstablished(int year);

    // Getters (const)
    string getDeptName()    const;
    string getDeptCode()    const;
    string getHodName()     const;
    int    getEstablished() const;
    int    getFacultyCount()const;
    int    getCourseCount() const;
    const vector<string>& getFacultyIDs() const { return facultyIDs; }
    const vector<string>& getCourseOffered() const { return courseOffered; }

    // Management
    void addFaculty   (const string& facultyID);
    void removeFaculty(const string& facultyID);
    void addCourse    (const string& courseName);
    void showCourses  ()                          const;
    void showFaculty  ()                          const;

    // Static
    static int getTotalDepartments();

    // Implement abstract interface
    void generateReport() const override;

    // Function overloading — display brief or detailed
    void display()                    const;
    void display(bool detailed)       const;

    // Operator overloading — compare departments by faculty count
    bool operator>(const Department& other) const;

    // Operator overloading — merge two departments' course lists
    Department operator+(const Department& other) const;
};

#endif
