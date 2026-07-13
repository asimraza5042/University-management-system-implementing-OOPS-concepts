#ifndef GRADUATE_STUDENT_H
#define GRADUATE_STUDENT_H

#include "Student.h"
using namespace std;

// ============================================================
// CLASS: GraduateStudent
// OOP Concepts: Multilevel Inheritance (Person->Student->GraduateStudent),
//               Function Overriding, Encapsulation
// ============================================================
class GraduateStudent : public Student {
private:
    string thesisTitle;
    string supervisorName;
    string researchArea;
    bool   isFunded;
    double stipend;

public:
    // Default Constructor
    GraduateStudent();

    // Parameterized Constructor
    GraduateStudent(const string& name, int age, const string& cnic,
                    const string& email, const string& phone,
                    const string& studentID, const string& program,
                    int semester, double gpa,
                    const string& thesisTitle, const string& supervisor,
                    const string& researchArea, bool funded, double stipend);

    // Copy Constructor
    GraduateStudent(const GraduateStudent& other);

    // Destructor
    ~GraduateStudent() override;

    // Setters
    void setThesisTitle   (const string& title);
    void setSupervisorName(const string& supervisor);
    void setResearchArea  (const string& area);
    void setFunded        (bool funded);
    void setStipend       (double amount);

    // Getters (const)
    string getThesisTitle()    const;
    string getSupervisorName() const;
    string getResearchArea()   const;
    bool   getIsFunded()       const;
    double getStipend()        const;

    // Override virtual functions
    void   displayInfo() const override;
    string getRole()     const override;

    // Overloaded function — submit thesis with/without abstract
    void submitThesis();
    void submitThesis(const string& abstractText);
};

#endif
