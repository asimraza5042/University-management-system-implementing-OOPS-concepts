#include <iostream>
#include <iomanip>
#include <fstream>
#include "../include/University.h"
using namespace std;

// ============================================================
// Utility — print a section banner
// ============================================================
void banner(const string& title) {
    cout << "\n";
    cout << "##################################################\n";
    cout << "  " << title << "\n";
    cout << "##################################################\n";
}

// ============================================================
// Demo: Runtime Polymorphism via base pointer
// ============================================================
void demonstratePolymorphism(Person* persons[], int count) {
    banner("RUNTIME POLYMORPHISM (virtual dispatch)");
    for (int i = 0; i < count; i++) {
        cout << "\nRole: " << persons[i]->getRole() << "\n";
        persons[i]->displayInfo();
        cout << persons[i]->greet() << "\n";     // inline function via this pointer
    }
}

// ============================================================
// Demo: Function Templates
// ============================================================
void demonstrateTemplates() {
    banner("FUNCTION TEMPLATES");

    vector<double> gpas   = {3.2, 3.8, 2.9, 3.5, 4.0, 2.5};
    vector<int>    credits = {3, 4, 2, 3, 4, 1};
    vector<string> names   = {"Ali", "Sara", "Zaid", "Maham"};

    cout << "\n--- GPA Analysis (double) ---\n";
    cout << "  Max GPA     : " << findMax(gpas)          << "\n";
    cout << "  Min GPA     : " << findMin(gpas)          << "\n";
    cout << "  Average GPA : " << fixed << setprecision(2)
                               << computeAverage(gpas)    << "\n";

    sortAscending(gpas);
    printAll(gpas, "Sorted GPAs");

    cout << "\n--- Credit Hours Analysis (int) ---\n";
    cout << "  Max Credits : " << findMax(credits) << "\n";
    cout << "  Total Avg   : " << computeAverage(credits) << "\n";

    cout << "\n--- Names Analysis (string) ---\n";
    cout << "  Alphabetically Last : " << findMax(names) << "\n";
    sortAscending(names);
    printAll(names, "Sorted Names");
}

// ============================================================
// Demo: Class Template DataStore
// ============================================================
void demonstrateDataStore() {
    banner("CLASS TEMPLATE — DataStore<T>");

    // Generic DataStore for strings
    DataStore<string> courseStore("Course Names", 10);
    courseStore.add("Data Structures");
    courseStore.add("OOP in C++");
    courseStore.add("Database Systems");
    courseStore.add("Computer Networks");
    courseStore.displayAll();

    // Template operator[]
    cout << "\nAccessing via operator[]: " << courseStore[0] << "\n";
    cout << "Remaining slots: " << courseStore.remaining() << "\n";

    // Merging two DataStores with operator+
    DataStore<string> electivesStore("Electives", 5);
    electivesStore.add("Artificial Intelligence");
    electivesStore.add("Mobile App Dev");

    DataStore<string> merged = courseStore + electivesStore;
    merged.displayAll();

    // Specialized DataStore<double> with statistics
    cout << "\n--- Specialized DataStore<double> ---\n";
    DataStore<double> gpaStore("GPA Records", 20);
    gpaStore.add(3.2); gpaStore.add(3.8);
    gpaStore.add(2.9); gpaStore.add(3.5);
    gpaStore.add(4.0); gpaStore.add(2.5);
    gpaStore.displayAll();
    gpaStore.displayStats();
}

// ============================================================
// MAIN
// ============================================================
void runAutomatedDemo() {
    cout << fixed << setprecision(2);

    banner("UNIVERSITY MANAGEMENT SYSTEM — C++ OOP PROJECT");
    cout << "Author  : Student, BSCS\n";
    cout << "Version : 1.0\n";

    // =========================================================
    // 1. CREATE UNIVERSITY
    // =========================================================
    banner("1. CREATING UNIVERSITY");

    University uni("FAST National University", "Rawalpindi", 1985);
    uni.displaySummary();

    cout << "\n[Static] Total universities created: "
         << University::getTotalUniversities() << "\n";

    // =========================================================
    // 2. DEPARTMENTS
    // =========================================================
    banner("2. DEPARTMENTS — Encapsulation + Operator Overloading");

    Department cs("Computer Science", "CS", "Dr. Ayesha Malik", 1990);
    cs.addCourse("Data Structures");
    cs.addCourse("OOP in C++");
    cs.addCourse("Database Systems");

    Department ee("Electrical Engineering", "EE", "Dr. Imran Shah", 1988);
    ee.addCourse("Circuit Analysis");
    ee.addCourse("Digital Logic");

    Department math("Mathematics", "MTH", "Dr. Sana Javed", 1985);
    math.addCourse("Calculus");
    math.addCourse("Linear Algebra");

    uni.addDepartment(cs);
    uni.addDepartment(ee);
    uni.addDepartment(math);

    // Operator+= on university
    Department bba("Business Administration", "BBA", "Dr. Hira Baig", 2005);
    uni += bba;

    // Operator+ on departments (merge)
    cout << "\n--- Merged Dept (CS + EE using operator+) ---\n";
    Department merged = cs + ee;
    merged.display(true);

    // Operator> on departments
    cs.addFaculty("F001"); cs.addFaculty("F002"); cs.addFaculty("F003");
    ee.addFaculty("F004");
    cout << "\nCS has more faculty than EE: "
         << (cs > ee ? "Yes" : "No") << "\n";

    // =========================================================
    // 3. FACULTY  (Single Inheritance + Function Overloading)
    // =========================================================
    banner("3. FACULTY — Single Inheritance + Function Overloading");

    Faculty* f1 = new Faculty("Dr. Ayesha Malik", 45, "35201-1234567-8",
                              "ayesha@fast.edu.pk", "0321-1111111",
                              "F001", "Computer Science", "Associate Professor", 150000);
    f1->assignCourse("OOP in C++");
    f1->assignCourse("Data Structures");
    f1->displayInfo();

    // giveRaise overloading
    f1->giveRaise(10000);               // flat amount
    f1->giveRaise(5.0, true);           // by percentage

    Faculty* f2 = new Faculty("Dr. Imran Shah", 50, "35201-9876543-2",
                              "imran@fast.edu.pk", "0322-2222222",
                              "F002", "Electrical Engineering",
                              "Professor", 200000);
    f2->assignCourse("Circuit Analysis");

    // Operator> on faculty
    cout << "\nf2 earns more than f1: " << ((*f2) > (*f1) ? "Yes" : "No") << "\n";

    uni.addFaculty(f1);
    uni.addFaculty(f2);

    cout << "\n[Static] Total faculty created: "
         << Faculty::getTotalFaculty() << "\n";

    // =========================================================
    // 4. STUDENTS  (Single Inheritance + Operator Overloading)
    // =========================================================
    banner("4. STUDENTS — Single Inheritance + Function Overloading");

    Student* s1 = new Student("Ali Hassan", 20, "35201-2345678-9",
                              "ali@student.fast.edu.pk", "0333-1111111",
                              "S001", "BSCS", 3, 3.7);
    s1->enrollCourse("OOP in C++");
    s1->enrollCourse("Data Structures");
    s1->displayInfo();

    // promote() overloading
    s1->promote();            // unconditional
    s1->promote(3.5);         // conditional by minGPA

    Student* s2 = new Student("Sara Khalid", 21, "35201-3456789-0",
                              "sara@student.fast.edu.pk", "0333-2222222",
                              "S002", "BSCS", 2, 2.1);
    s2->enrollCourse("Calculus");
    s2->promote(3.0);        // will fail — GPA too low

    // Operator> on students
    cout << "\ns1's GPA > s2's GPA: " << ((*s1) > (*s2) ? "Yes" : "No") << "\n";

    // Operator== on Person
    cout << "s1 == s2 (same name+cnic): " << ((*s1) == (*s2) ? "Yes" : "No") << "\n";

    // operator<< 
    cout << "\nPrinting via operator<<: \n  " << *s1 << "\n  " << *s2 << "\n";

    uni.addStudent(s1);
    uni.addStudent(s2);

    cout << "\n[Static] Total students: " << Student::getTotalStudents() << "\n";

    // =========================================================
    // 5. GRADUATE STUDENTS  (Multilevel Inheritance)
    // =========================================================
    banner("5. GRADUATE STUDENTS — Multilevel Inheritance");

    GraduateStudent* gs1 = new GraduateStudent(
        "Zaid Mirza", 24, "35201-4567890-1",
        "zaid@student.fast.edu.pk", "0344-1111111",
        "GS001", "MSCS", 2, 3.9,
        "Deep Learning for Urdu NLP",
        "Dr. Ayesha Malik", "Machine Learning", true, 30000);

    gs1->displayInfo();
    gs1->submitThesis();
    gs1->submitThesis("This research explores deep learning models for Urdu NLP tasks.");
    gs1->enrollCourse("Advanced ML");
    gs1->promote(3.5);    // can use Student's method

    uni.addGradStudent(gs1);

    // =========================================================
    // 6. TEACHING ASSISTANT  (Multiple/Multilevel Inheritance)
    // =========================================================
    banner("6. TEACHING ASSISTANT — Multiple Inheritance");

    TeachingAssistant* ta1 = new TeachingAssistant(
        "Maham Tariq", 22, "35201-5678901-2",
        "maham@student.fast.edu.pk", "0355-1111111",
        "S003", "BSCS", 7, 3.8,
        "TA001", "OOP in C++", "Dr. Ayesha Malik",
        500.0, 10);

    ta1->displayInfo();
    ta1->conductSession();
    ta1->conductSession(90);    // overloaded
    cout << "\nWeekly Earnings: PKR " << ta1->getWeeklyEarnings() << "\n";

    uni.addTeachingAssistant(ta1);

    // =========================================================
    // 7. STAFF  (Hierarchical Inheritance)
    // =========================================================
    banner("7. STAFF — Hierarchical Inheritance");

    Staff* st1 = new Staff("Kamran Baig", 35, "35201-6789012-3",
                            "kamran@fast.edu.pk", "0366-1111111",
                            "ST001", "Admin Officer", "Administration",
                            60000, true);
    st1->displayInfo();
    st1->logAttendance();
    st1->logAttendance("Attended emergency meeting");

    Staff* st2 = new Staff("Nadia Aslam", 30, "35201-7890123-4",
                            "nadia@fast.edu.pk", "0377-2222222",
                            "ST002", "Librarian", "Library",
                            55000, false);

    uni.addStaff(st1);
    uni.addStaff(st2);

    // =========================================================
    // 8. COURSES  (Encapsulation + Operator Overloading)
    // =========================================================
    banner("8. COURSES — Encapsulation + Operator Overloading");

    Course c1("CS301", "OOP in C++", "Dr. Ayesha Malik", 3, 40,
              "Mon/Wed 10:00-11:30", "CS-101");
    Course c2("CS302", "Data Structures", "Dr. Ayesha Malik", 3, 35,
              "Tue/Thu 09:00-10:30", "CS-102");
    Course c3("EE201", "Circuit Analysis", "Dr. Imran Shah", 4, 30,
              "Mon/Wed/Fri 08:00-09:00", "EE-201");

    c1.displayInfo(true);
    c1.enrollStudent();
    c1.enrollStudent();
    cout << "Available seats in CS301: " << c1.getAvailableSeats() << "\n";

    // Operator< (by credit hours)
    cout << "\nCS301 < EE201 (fewer credits): " << (c1 < c3 ? "Yes" : "No") << "\n";

    // Operator== 
    Course c1copy(c1);
    cout << "c1 == c1copy: " << (c1 == c1copy ? "Yes" : "No") << "\n";

    // Operator+ (merge courses)
    Course combined = c1 + c2;
    cout << "\nMerged course: " << combined << "\n";

    // operator<<
    cout << "c1 via operator<<: " << c1 << "\n";

    uni.addCourse(c1);
    uni.addCourse(c2);
    uni.addCourse(c3);

    cout << "\n[Static] Total courses: " << Course::getTotalCourses() << "\n";

    // =========================================================
    // 9. COPY CONSTRUCTORS
    // =========================================================
    banner("9. COPY CONSTRUCTORS");

    Student s1Copy(*s1);   // Copy constructor called
    cout << "\ns1 copy created:\n";
    s1Copy.displayInfo();

    Faculty f1Copy(*f1);
    cout << "\nf1 copy created:\n";
    f1Copy.displayInfo();

    // =========================================================
    // 10. RUNTIME POLYMORPHISM (virtual dispatch)
    // =========================================================
    banner("10. RUNTIME POLYMORPHISM");

    // Array of base class pointers — each calls overridden displayInfo
    Person* people[] = { s1, f1, st1, gs1, ta1 };
    demonstratePolymorphism(people, 5);

    // =========================================================
    // 11. ABSTRACT CLASS + INTERFACE
    // =========================================================
    banner("11. ABSTRACT CLASS + INTERFACE (Reportable)");

    // Department implements Reportable — call via interface pointer
    Reportable* rptr = &cs;
    rptr->generateReport();

    // =========================================================
    // 12. STATIC MEMBERS SUMMARY
    // =========================================================
    banner("12. STATIC MEMBERS");

    cout << "Total Persons     : " << Person::getTotalPersons()       << "\n";
    cout << "Total Students    : " << Student::getTotalStudents()     << "\n";
    cout << "Total Faculty     : " << Faculty::getTotalFaculty()      << "\n";
    cout << "Total Staff       : " << Staff::getTotalStaff()          << "\n";
    cout << "Total Departments : " << Department::getTotalDepartments() << "\n";
    cout << "Total Courses     : " << Course::getTotalCourses()       << "\n";

    // =========================================================
    // 13. FUNCTION TEMPLATES
    // =========================================================
    demonstrateTemplates();

    // =========================================================
    // 14. CLASS TEMPLATE DataStore
    // =========================================================
    demonstrateDataStore();

    // =========================================================
    // 15. GPA + SALARY STATISTICS (templates inside University)
    // =========================================================
    banner("15. STATISTICS (templates + DataStore<double> specialization)");
    uni.showGpaStatistics();
    uni.showSalaryStats();

    // =========================================================
    // 16. FULL UNIVERSITY SUMMARY
    // =========================================================
    banner("16. FINAL UNIVERSITY SUMMARY");
    uni.displaySummary();

    cout << "\n[Program ends — destructors will now run.]\n\n";
}

// ============================================================
// Helper input routines for robust validation
// ============================================================
static string getSafeString(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin >> ws, value);
    return value;
}

static double getSafeDouble(const string& prompt, double minVal = 0.0, double maxVal = 10000000.0) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (value >= minVal && value <= maxVal) {
                break;
            }
        }
        cout << "[Invalid input] Please enter a value between " << minVal << " and " << maxVal << ".\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
    return value;
}

static int getSafeInt(const string& prompt, int minVal = 0, int maxVal = 1000000) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (value >= minVal && value <= maxVal) {
                break;
            }
        }
        cout << "[Invalid input] Please enter an integer between " << minVal << " and " << maxVal << ".\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
    return value;
}

static bool getSafeBool(const string& prompt) {
    while (true) {
        string input = getSafeString(prompt + " (y/n): ");
        if (input == "y" || input == "Y" || input == "yes" || input == "Yes") {
            return true;
        }
        if (input == "n" || input == "N" || input == "no" || input == "No") {
            return false;
        }
        cout << "[Invalid input] Please enter y or n.\n";
    }
}

// ============================================================
// Interactive Menu System
// ============================================================
void runInteractiveMenu() {
    University uni("My National University", "Islamabad", 2026);
    
    // Auto-load default data if it exists
    string defaultFilename = "university_data.txt";
    ifstream checkFile(defaultFilename);
    if (checkFile.good()) {
        checkFile.close();
        if (uni.loadFromFile(defaultFilename)) {
            cout << "\n[System] Automatically loaded existing university data from '" << defaultFilename << "'!\n";
        }
    } else {
        cout << "\n[System] No existing data file found. Starting with a blank university.\n";
    }

    while (true) {
        cout << "\n==================================================\n";
        cout << "            UNIVERSITY MANAGEMENT SYSTEM\n";
        cout << "==================================================\n";
        cout << "  1. View University Summary & Statistics\n";
        cout << "  2. Student Management (Undergrad, Graduate, TAs)\n";
        cout << "  3. Faculty Management (Assign courses, Raises)\n";
        cout << "  4. Staff Management (Log attendance)\n";
        cout << "  5. Course & Department Management\n";
        cout << "  6. Load / Save University Data\n";
        cout << "  7. Return to Main Menu\n";
        cout << "==================================================\n";
        int choice = getSafeInt("Enter your choice (1-7): ", 1, 7);

        if (choice == 1) {
            cout << "\n================ UNIVERSITY DETAILS ================\n";
            uni.displaySummary(true); // detailed summary
            cout << "\n================ STATISTICS SUMMARY ================\n";
            uni.showGpaStatistics();
            uni.showSalaryStats();
        } 
        else if (choice == 2) {
            while (true) {
                cout << "\n--- Student Management ---\n";
                cout << "  1. Display All Students\n";
                cout << "  2. Add Undergraduate Student\n";
                cout << "  3. Add Graduate Student\n";
                cout << "  4. Add Teaching Assistant\n";
                cout << "  5. Enroll Student in Course\n";
                cout << "  6. Promote Student\n";
                cout << "  7. Remove Student\n";
                cout << "  8. Back to University Menu\n";
                int subChoice = getSafeInt("Enter choice (1-8): ", 1, 8);

                if (subChoice == 1) {
                    uni.displayAllStudents();
                } 
                else if (subChoice == 2) {
                    string name = getSafeString("Enter Name: ");
                    int age = getSafeInt("Enter Age: ", 15, 100);
                    string cnic = getSafeString("Enter CNIC (xxxxx-xxxxxxx-x): ");
                    string email = getSafeString("Enter Email: ");
                    string phone = getSafeString("Enter Phone: ");
                    string id = getSafeString("Enter Student ID: ");
                    string prog = getSafeString("Enter Program (e.g. BSCS): ");
                    int sem = getSafeInt("Enter Semester: ", 1, 12);
                    double gpa = getSafeDouble("Enter GPA (0.0-4.0): ", 0.0, 4.0);

                    uni.addStudent(new Student(name, age, cnic, email, phone, id, prog, sem, gpa));
                } 
                else if (subChoice == 3) {
                    string name = getSafeString("Enter Name: ");
                    int age = getSafeInt("Enter Age: ", 15, 100);
                    string cnic = getSafeString("Enter CNIC (xxxxx-xxxxxxx-x): ");
                    string email = getSafeString("Enter Email: ");
                    string phone = getSafeString("Enter Phone: ");
                    string id = getSafeString("Enter Student ID: ");
                    string prog = getSafeString("Enter Program (e.g. MSCS): ");
                    int sem = getSafeInt("Enter Semester: ", 1, 12);
                    double gpa = getSafeDouble("Enter GPA (0.0-4.0): ", 0.0, 4.0);
                    string thesis = getSafeString("Enter Thesis Title: ");
                    string supervisor = getSafeString("Enter Supervisor Name: ");
                    string area = getSafeString("Enter Research Area: ");
                    bool funded = getSafeBool("Is Funded?");
                    double stipend = getSafeDouble("Enter Stipend Amount: ", 0, 1000000);

                    uni.addGradStudent(new GraduateStudent(name, age, cnic, email, phone, id, prog, sem, gpa, thesis, supervisor, area, funded, stipend));
                } 
                else if (subChoice == 4) {
                    string name = getSafeString("Enter Name: ");
                    int age = getSafeInt("Enter Age: ", 15, 100);
                    string cnic = getSafeString("Enter CNIC (xxxxx-xxxxxxx-x): ");
                    string email = getSafeString("Enter Email: ");
                    string phone = getSafeString("Enter Phone: ");
                    string id = getSafeString("Enter Student ID: ");
                    string prog = getSafeString("Enter Program (e.g. BSCS): ");
                    int sem = getSafeInt("Enter Semester: ", 1, 12);
                    double gpa = getSafeDouble("Enter GPA (0.0-4.0): ", 0.0, 4.0);
                    string taID = getSafeString("Enter TA ID: ");
                    string courseCode = getSafeString("Enter Assigned Course Code: ");
                    string supervisor = getSafeString("Enter Supervising Professor: ");
                    double hourlyRate = getSafeDouble("Enter Hourly Rate: ", 0, 10000);
                    int hours = getSafeInt("Enter Hours per Week: ", 0, 40);

                    uni.addTeachingAssistant(new TeachingAssistant(name, age, cnic, email, phone, id, prog, sem, gpa, taID, courseCode, supervisor, hourlyRate, hours));
                } 
                else if (subChoice == 5) {
                    string sId = getSafeString("Enter Student ID: ");
                    Student* s = uni.findStudent(sId);
                    if (!s) {
                        cout << "[Error] Student not found.\n";
                    } else {
                        string cCode = getSafeString("Enter Course Name to Enroll in: ");
                        s->enrollCourse(cCode);
                    }
                } 
                else if (subChoice == 6) {
                    string sId = getSafeString("Enter Student ID: ");
                    Student* s = uni.findStudent(sId);
                    if (!s) {
                        cout << "[Error] Student not found.\n";
                    } else {
                        bool useGpa = getSafeBool("Promote based on minimum GPA?");
                        if (useGpa) {
                            double minG = getSafeDouble("Enter minimum GPA: ", 0.0, 4.0);
                            s->promote(minG);
                        } else {
                            s->promote();
                        }
                    }
                } 
                else if (subChoice == 7) {
                    string sId = getSafeString("Enter Student ID to Remove: ");
                    uni.removeStudent(sId);
                } 
                else {
                    break;
                }
            }
        } 
        else if (choice == 3) {
            while (true) {
                cout << "\n--- Faculty Management ---\n";
                cout << "  1. Display All Faculty\n";
                cout << "  2. Add Faculty Member\n";
                cout << "  3. Assign Course to Faculty\n";
                cout << "  4. Give Raise to Faculty\n";
                cout << "  5. Remove Faculty Member\n";
                cout << "  6. Back to University Menu\n";
                int subChoice = getSafeInt("Enter choice (1-6): ", 1, 6);

                if (subChoice == 1) {
                    uni.displayAllFaculty();
                } 
                else if (subChoice == 2) {
                    string name = getSafeString("Enter Name: ");
                    int age = getSafeInt("Enter Age: ", 20, 100);
                    string cnic = getSafeString("Enter CNIC (xxxxx-xxxxxxx-x): ");
                    string email = getSafeString("Enter Email: ");
                    string phone = getSafeString("Enter Phone: ");
                    string id = getSafeString("Enter Faculty ID: ");
                    string dept = getSafeString("Enter Department Name: ");
                    string desig = getSafeString("Enter Designation (e.g. Assistant Professor): ");
                    double salary = getSafeDouble("Enter Monthly Salary: ", 0, 5000000);

                    uni.addFaculty(new Faculty(name, age, cnic, email, phone, id, dept, desig, salary));
                } 
                else if (subChoice == 3) {
                    string fId = getSafeString("Enter Faculty ID: ");
                    Faculty* f = uni.findFaculty(fId);
                    if (!f) {
                        cout << "[Error] Faculty not found.\n";
                    } else {
                        string cCode = getSafeString("Enter Course Name to Assign: ");
                        f->assignCourse(cCode);
                    }
                } 
                else if (subChoice == 4) {
                    string fId = getSafeString("Enter Faculty ID: ");
                    Faculty* f = uni.findFaculty(fId);
                    if (!f) {
                        cout << "[Error] Faculty not found.\n";
                    } else {
                        bool isPct = getSafeBool("Give raise by percentage?");
                        double val = getSafeDouble(isPct ? "Enter raise percentage (0-100%): " : "Enter flat salary increase (PKR): ", 0, 1000000);
                        f->giveRaise(val, isPct);
                    }
                } 
                else if (subChoice == 5) {
                    string fId = getSafeString("Enter Faculty ID to Remove: ");
                    uni.removeFaculty(fId);
                } 
                else {
                    break;
                }
            }
        } 
        else if (choice == 4) {
            while (true) {
                cout << "\n--- Staff Management ---\n";
                cout << "  1. Display All Staff\n";
                cout << "  2. Add Staff Member\n";
                cout << "  3. Back to University Menu\n";
                int subChoice = getSafeInt("Enter choice (1-3): ", 1, 3);

                if (subChoice == 1) {
                    uni.displayAllStaff();
                } 
                else if (subChoice == 2) {
                    string name = getSafeString("Enter Name: ");
                    int age = getSafeInt("Enter Age: ", 18, 100);
                    string cnic = getSafeString("Enter CNIC (xxxxx-xxxxxxx-x): ");
                    string email = getSafeString("Enter Email: ");
                    string phone = getSafeString("Enter Phone: ");
                    string id = getSafeString("Enter Staff ID: ");
                    string title = getSafeString("Enter Job Title: ");
                    string dept = getSafeString("Enter Department Name: ");
                    double salary = getSafeDouble("Enter Monthly Salary: ", 0, 1000000);
                    bool ft = getSafeBool("Is Full-Time?");

                    uni.addStaff(new Staff(name, age, cnic, email, phone, id, title, dept, salary, ft));
                } 
                else {
                    break;
                }
            }
        } 
        else if (choice == 5) {
            while (true) {
                cout << "\n--- Course & Department Management ---\n";
                cout << "  1. Display All Departments\n";
                cout << "  2. Display All Courses\n";
                cout << "  3. Add Department\n";
                cout << "  4. Add Course\n";
                cout << "  5. Back to University Menu\n";
                int subChoice = getSafeInt("Enter choice (1-5): ", 1, 5);

                if (subChoice == 1) {
                    uni.displayDepartments();
                } 
                else if (subChoice == 2) {
                    uni.displayCourses();
                } 
                else if (subChoice == 3) {
                    string name = getSafeString("Enter Department Name: ");
                    string code = getSafeString("Enter Department Code: ");
                    string hod = getSafeString("Enter HOD Name: ");
                    int est = getSafeInt("Enter Established Year: ", 1800, 2026);

                    uni.addDepartment(Department(name, code, hod, est));
                } 
                else if (subChoice == 4) {
                    string code = getSafeString("Enter Course Code: ");
                    string name = getSafeString("Enter Course Name: ");
                    string inst = getSafeString("Enter Instructor Name: ");
                    int credits = getSafeInt("Enter Credit Hours (1-6): ", 1, 6);
                    int cap = getSafeInt("Enter Class Capacity (1-200): ", 1, 200);
                    string sched = getSafeString("Enter Schedule (e.g. Mon/Wed 10:00): ");
                    string room = getSafeString("Enter Room Location: ");

                    uni.addCourse(Course(code, name, inst, credits, cap, sched, room));
                } 
                else {
                    break;
                }
            }
        } 
        else if (choice == 6) {
            cout << "\n--- File Operations ---\n";
            cout << "  1. Load from file\n";
            cout << "  2. Save to file\n";
            int subChoice = getSafeInt("Enter choice (1-2): ", 1, 2);
            string filename = getSafeString("Enter filename (default: university_data.txt): ");
            if (filename.empty()) filename = "university_data.txt";

            if (subChoice == 1) {
                if (uni.loadFromFile(filename)) {
                    cout << "[Success] University data successfully loaded from '" << filename << "'!\n";
                } else {
                    cout << "[Error] Failed to open/read from file '" << filename << "'.\n";
                }
            } else {
                if (uni.saveToFile(filename)) {
                    cout << "[Success] University data successfully saved to '" << filename << "'!\n";
                } else {
                    cout << "[Error] Failed to write to file '" << filename << "'.\n";
                }
            }
        } 
        else {
            cout << "\nReturning to main bootloader...\n";
            break;
        }
    }
}

// ============================================================
// MAIN ENTRY POINT
// ============================================================
int main() {
    cout << fixed << setprecision(2);
    
    while (true) {
        banner("UNIVERSITY MANAGEMENT SYSTEM BOOTLOADER");
        cout << "  1. Run Interactive University Management CLI\n";
        cout << "  2. Run Automated OOP Concept Demonstration / Test Suite\n";
        cout << "  3. Exit\n";
        cout << "==================================================\n";
        
        int choice = getSafeInt("Enter choice (1-3): ", 1, 3);
        if (choice == 1) {
            runInteractiveMenu();
        } 
        else if (choice == 2) {
            runAutomatedDemo();
        } 
        else {
            cout << "\nThank you for using the University Management System. Goodbye!\n";
            break;
        }
    }
    return 0;
}
