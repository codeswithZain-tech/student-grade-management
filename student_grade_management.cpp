#include <iostream>
#include <fstream>
#include <cstring>
#include <iomanip>
#include <cstdlib>

using namespace std;

// Maximum limits
const int MAX_STUDENTS = 200;
const int MAX_COURSES = 50;
const int MAX_ENROLLMENTS = 500;
const int MAX_ASSESSMENTS = 1000;
const int MAX_NAME_LEN = 100;

// Student structure
struct Student {
    int id;
    char name[MAX_NAME_LEN];
    char email[MAX_NAME_LEN];
    char department[MAX_NAME_LEN];
    int semester;
};

// Course structure
struct Course {
    int id;
    char code[20];
    char name[MAX_NAME_LEN];
    int creditHours;
    double weightageAssignments;
    double weightageQuizzes;
    double weightageMidterm;
    double weightageFinal;
};

// Enrollment structure
struct Enrollment {
    int studentId;
    int courseId;
    char semester[20];
    int year;
};

// Assessment structure
struct Assessment {
    int studentId;
    int courseId;
    double assignments;
    double quizzes;
    double midterm;
    double finalExam;
    double totalMarks;
    char grade;
};

// Global arrays
Student students[MAX_STUDENTS];
Course courses[MAX_COURSES];
Enrollment enrollments[MAX_ENROLLMENTS];
Assessment assessments[MAX_ASSESSMENTS];

int studentCount = 0;
int courseCount = 0;
int enrollmentCount = 0;
int assessmentCount = 0;

// File paths
const char STUDENT_FILE[] = "students.csv";
const char COURSE_FILE[] = "courses.csv";
const char ENROLLMENT_FILE[] = "enrollments.csv";
const char ASSESSMENT_FILE[] = "assessments.csv";

// Function declarations
void mainMenu();
void studentManagement();
void courseManagement();
void enrollmentManagement();
void assessmentManagement();
void generateReports();
void saveAllData();
void loadAllData();
void clearInputBuffer();

// Student functions
void addStudent();
void deleteStudent();
void modifyStudent();
void displayAllStudents();
void searchStudent();

// Course functions
void addCourse();
void deleteCourse();
void modifyCourse();
void displayAllCourses();

// Enrollment functions
void enrollStudent();
void dropCourse();
void displayEnrollments();
void displayStudentsInCourse();

// Assessment functions
void enterMarks();
void calculateFinalGrade();
void displayStudentReport();
void displayCourseReport();

// Helper functions
void copy(char* dest, const char* src);
bool compare(const char* str1, const char* str2);
void EnterString(char* arr);
void EnterInt(int& value);
void EnterDouble(double& value);
char calculateLetterGrade(double marks);

int main() {
    loadAllData();
    mainMenu();
    saveAllData();
    return 0;
}

void clearInputBuffer() {
    cin.clear();
    cin.ignore(1000, '\n');
}

void mainMenu() {
    int choice;
    do {
        cout << "\n" << string(60, '=') << endl;
        cout << "     STUDENT ASSESSMENT MANAGEMENT SYSTEM" << endl;
        cout << string(60, '=') << endl;
        cout << "  1. Student Management" << endl;
        cout << "  2. Course Management" << endl;
        cout << "  3. Enrollment Management" << endl;
        cout << "  4. Assessment & Marks" << endl;
        cout << "  5. Generate Reports" << endl;
        cout << "  6. Save & Exit" << endl;
        cout << string(60, '=') << endl;
        cout << "Enter your choice: ";
        
        if(!(cin >> choice)) {
            clearInputBuffer();
            cout << "Invalid input! Please enter a number.\n";
            continue;
        }
        
        switch(choice) {
            case 1: studentManagement(); break;
            case 2: courseManagement(); break;
            case 3: enrollmentManagement(); break;
            case 4: assessmentManagement(); break;
            case 5: generateReports(); break;
            case 6: cout << "\nSaving data... Goodbye!\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while(choice != 6);
}

void studentManagement() {
    int choice;
    do {
        cout << "\n--- STUDENT MANAGEMENT ---" << endl;
        cout << "1. Add Student" << endl;
        cout << "2. Delete Student" << endl;
        cout << "3. Modify Student" << endl;
        cout << "4. Display All Students" << endl;
        cout << "5. Search Student" << endl;
        cout << "6. Back to Main Menu" << endl;
        cout << "Choice: ";
        
        if(!(cin >> choice)) {
            clearInputBuffer();
            cout << "Invalid input!\n";
            continue;
        }
        
        switch(choice) {
            case 1: addStudent(); break;
            case 2: deleteStudent(); break;
            case 3: modifyStudent(); break;
            case 4: displayAllStudents(); break;
            case 5: searchStudent(); break;
            case 6: break;
            default: cout << "Invalid choice!\n";
        }
    } while(choice != 6);
}

void addStudent() {
    if(studentCount >= MAX_STUDENTS) {
        cout << "Maximum students reached!\n";
        return;
    }
    
    Student s;
    cout << "\n--- Add New Student ---" << endl;
    cout << "Student ID: ";
    EnterInt(s.id);
    
    for(int i = 0; i < studentCount; i++) {
        if(students[i].id == s.id) {
            cout << "Student ID already exists!\n";
            return;
        }
    }
    
    cout << "Student Name: ";
    EnterString(s.name);
    cout << "Email: ";
    EnterString(s.email);
    cout << "Department: ";
    EnterString(s.department);
    cout << "Semester: ";
    EnterInt(s.semester);
    
    students[studentCount++] = s;
    cout << "Student added successfully!\n";
}

void deleteStudent() {
    int id;
    cout << "Enter Student ID to delete: ";
    EnterInt(id);
    
    int index = -1;
    for(int i = 0; i < studentCount; i++) {
        if(students[i].id == id) {
            index = i;
            break;
        }
    }
    
    if(index == -1) {
        cout << "Student not found!\n";
        return;
    }
    
    for(int i = index; i < studentCount - 1; i++) {
        students[i] = students[i + 1];
    }
    studentCount--;
    
    for(int i = 0; i < enrollmentCount; i++) {
        if(enrollments[i].studentId == id) {
            for(int j = i; j < enrollmentCount - 1; j++) {
                enrollments[j] = enrollments[j + 1];
            }
            enrollmentCount--;
            i--;
        }
    }
    
    for(int i = 0; i < assessmentCount; i++) {
        if(assessments[i].studentId == id) {
            for(int j = i; j < assessmentCount - 1; j++) {
                assessments[j] = assessments[j + 1];
            }
            assessmentCount--;
            i--;
        }
    }
    
    cout << "Student and all related data deleted!\n";
}

void modifyStudent() {
    int id;
    cout << "Enter Student ID to modify: ";
    EnterInt(id);
    
    for(int i = 0; i < studentCount; i++) {
        if(students[i].id == id) {
            cout << "\nCurrent Details:" << endl;
            cout << "Name: " << students[i].name << endl;
            cout << "Email: " << students[i].email << endl;
            cout << "Department: " << students[i].department << endl;
            cout << "Semester: " << students[i].semester << endl;
            
            cout << "\nEnter New Details:" << endl;
            cout << "Name: ";
            EnterString(students[i].name);
            cout << "Email: ";
            EnterString(students[i].email);
            cout << "Department: ";
            EnterString(students[i].department);
            cout << "Semester: ";
            EnterInt(students[i].semester);
            
            cout << "Student updated successfully!\n";
            return;
        }
    }
    cout << "Student not found!\n";
}

void displayAllStudents() {
    if(studentCount == 0) {
        cout << "\nNo students found!\n";
        return;
    }
    
    cout << "\n" << string(100, '=') << endl;
    cout << left 
         << setw(10) << "ID"
         << setw(25) << "Name"
         << setw(30) << "Email"
         << setw(25) << "Department"
         << setw(35) << "Semester" << endl;
    cout << string(100, '=') << endl;
    
    for(int i = 0; i < studentCount; i++) {
        cout << left 
             << setw(10) << students[i].id
             << setw(25) << students[i].name
             << setw(30) << students[i].email
             << setw(30) << students[i].department
             << setw(30) << students[i].semester << endl;
    }
    cout << string(100, '=') << endl;
}

void searchStudent() {
    int id;
    cout << "Enter Student ID to search: ";
    EnterInt(id);
    
    for(int i = 0; i < studentCount; i++) {
        if(students[i].id == id) {
            cout << "\n--- STUDENT FOUND ---" << endl;
            cout << "ID: " << students[i].id << endl;
            cout << "Name: " << students[i].name << endl;
            cout << "Email: " << students[i].email << endl;
            cout << "Department: " << students[i].department << endl;
            cout << "Semester: " << students[i].semester << endl;
            return;
        }
    }
    cout << "Student not found!\n";
}

void courseManagement() {
    int choice;
    do {
        cout << "\n--- COURSE MANAGEMENT ---" << endl;
        cout << "1. Add Course" << endl;
        cout << "2. Delete Course" << endl;
        cout << "3. Modify Course" << endl;
        cout << "4. Display All Courses" << endl;
        cout << "5. Back to Main Menu" << endl;
        cout << "Choice: ";
        
        if(!(cin >> choice)) {
            clearInputBuffer();
            cout << "Invalid input!\n";
            continue;
        }
        
        switch(choice) {
            case 1: addCourse(); break;
            case 2: deleteCourse(); break;
            case 3: modifyCourse(); break;
            case 4: displayAllCourses(); break;
            case 5: break;
            default: cout << "Invalid choice!\n";
        }
    } while(choice != 5);
}

void addCourse() {
    if(courseCount >= MAX_COURSES) {
        cout << "Maximum courses reached!\n";
        return;
    }
    
    Course c;
    cout << "\n--- Add New Course ---" << endl;
    cout << "Course ID: ";
    EnterInt(c.id);
    
    for(int i = 0; i < courseCount; i++) {
        if(courses[i].id == c.id) {
            cout << "Course ID already exists!\n";
            return;
        }
    }
    
    cout << "Course Code (e.g., CS101): ";
    EnterString(c.code);
    cout << "Course Name: ";
    EnterString(c.name);
    cout << "Credit Hours: ";
    EnterInt(c.creditHours);
    
    cout << "\n--- Assessment Weightages (Total must be 100%) ---" << endl;
    cout << "Assignments (%): ";
    EnterDouble(c.weightageAssignments);
    cout << "Quizzes (%): ";
    EnterDouble(c.weightageQuizzes);
    cout << "Midterm (%): ";
    EnterDouble(c.weightageMidterm);
    cout << "Final Exam (%): ";
    EnterDouble(c.weightageFinal);
    
    double total = c.weightageAssignments + c.weightageQuizzes + 
                   c.weightageMidterm + c.weightageFinal;
    
    if(total != 100 && total > 0) {
        cout << "Warning: Total weightage is " << total << "%. Normalizing..." << endl;
        double factor = 100.0 / total;
        c.weightageAssignments *= factor;
        c.weightageQuizzes *= factor;
        c.weightageMidterm *= factor;
        c.weightageFinal *= factor;
    }
    
    courses[courseCount++] = c;
    cout << "Course added successfully!\n";
}

void deleteCourse() {
    int id;
    cout << "Enter Course ID to delete: ";
    EnterInt(id);
    
    int index = -1;
    for(int i = 0; i < courseCount; i++) {
        if(courses[i].id == id) {
            index = i;
            break;
        }
    }
    
    if(index == -1) {
        cout << "Course not found!\n";
        return;
    }
    
    for(int i = index; i < courseCount - 1; i++) {
        courses[i] = courses[i + 1];
    }
    courseCount--;
    
    for(int i = 0; i < enrollmentCount; i++) {
        if(enrollments[i].courseId == id) {
            for(int j = i; j < enrollmentCount - 1; j++) {
                enrollments[j] = enrollments[j + 1];
            }
            enrollmentCount--;
            i--;
        }
    }
    
    for(int i = 0; i < assessmentCount; i++) {
        if(assessments[i].courseId == id) {
            for(int j = i; j < assessmentCount - 1; j++) {
                assessments[j] = assessments[j + 1];
            }
            assessmentCount--;
            i--;
        }
    }
    
    cout << "Course deleted successfully!\n";
}

void modifyCourse() {
    int id;
    cout << "Enter Course ID to modify: ";
    EnterInt(id);
    
    for(int i = 0; i < courseCount; i++) {
        if(courses[i].id == id) {
            cout << "\nCurrent Course Details:" << endl;
            cout << "Code: " << courses[i].code << endl;
            cout << "Name: " << courses[i].name << endl;
            cout << "Credit Hours: " << courses[i].creditHours << endl;
            cout << "Weightages - Assignments: " << courses[i].weightageAssignments 
                 << "%, Quizzes: " << courses[i].weightageQuizzes 
                 << "%, Midterm: " << courses[i].weightageMidterm 
                 << "%, Final: " << courses[i].weightageFinal << "%" << endl;
            
            cout << "\nEnter New Details:" << endl;
            cout << "Course Code: ";
            EnterString(courses[i].code);
            cout << "Course Name: ";
            EnterString(courses[i].name);
            cout << "Credit Hours: ";
            EnterInt(courses[i].creditHours);
            cout << "Assignments (%): ";
            EnterDouble(courses[i].weightageAssignments);
            cout << "Quizzes (%): ";
            EnterDouble(courses[i].weightageQuizzes);
            cout << "Midterm (%): ";
            EnterDouble(courses[i].weightageMidterm);
            cout << "Final Exam (%): ";
            EnterDouble(courses[i].weightageFinal);
            
            cout << "Course updated successfully!\n";
            return;
        }
    }
    cout << "Course not found!\n";
}

void displayAllCourses() {
    if(courseCount == 0) {
        cout << "\nNo courses found!\n";
        return;
    }
    
    cout << "\n" << string(110, '=') << endl;
    cout << left 
         << setw(8) << "ID"
         << setw(12) << "Code"
         << setw(35) << "Course Name"
         << setw(10) << "Credits"
         << setw(45) << "Weightages (Assign/Quiz/Mid/Final)" << endl;
    cout << string(110, '=') << endl;
    
    for(int i = 0; i < courseCount; i++) {
        cout << left 
             << setw(8) << courses[i].id
             << setw(12) << courses[i].code
             << setw(35) << courses[i].name
             << setw(10) << courses[i].creditHours;
        
        // Format weightages nicely
        cout << fixed << setprecision(0);
        cout << setw(8) << courses[i].weightageAssignments << "/"
             << setw(8) << courses[i].weightageQuizzes << "/"
             << setw(8) << courses[i].weightageMidterm << "/"
             << setw(8) << courses[i].weightageFinal << endl;
    }
    cout << string(110, '=') << endl;
}

void enrollmentManagement() {
    int choice;
    do {
        cout << "\n--- ENROLLMENT MANAGEMENT ---" << endl;
        cout << "1. Enroll Student in Course" << endl;
        cout << "2. Drop Course" << endl;
        cout << "3. Display All Enrollments" << endl;
        cout << "4. Display Students in Course" << endl;
        cout << "5. Back to Main Menu" << endl;
        cout << "Choice: ";
        
        if(!(cin >> choice)) {
            clearInputBuffer();
            cout << "Invalid input!\n";
            continue;
        }
        
        switch(choice) {
            case 1: enrollStudent(); break;
            case 2: dropCourse(); break;
            case 3: displayEnrollments(); break;
            case 4: displayStudentsInCourse(); break;
            case 5: break;
            default: cout << "Invalid choice!\n";
        }
    } while(choice != 5);
}

void enrollStudent() {
    if(enrollmentCount >= MAX_ENROLLMENTS) {
        cout << "Maximum enrollments reached!\n";
        return;
    }
    
    Enrollment e;
    
    displayAllStudents();
    cout << "\nEnter Student ID: ";
    EnterInt(e.studentId);
    
    bool studentExists = false;
    for(int i = 0; i < studentCount; i++) {
        if(students[i].id == e.studentId) {
            studentExists = true;
            break;
        }
    }
    if(!studentExists) {
        cout << "Student not found!\n";
        return;
    }
    
    displayAllCourses();
    cout << "\nEnter Course ID: ";
    EnterInt(e.courseId);
    
    bool courseExists = false;
    for(int i = 0; i < courseCount; i++) {
        if(courses[i].id == e.courseId) {
            courseExists = true;
            break;
        }
    }
    if(!courseExists) {
        cout << "Course not found!\n";
        return;
    }
    
    for(int i = 0; i < enrollmentCount; i++) {
        if(enrollments[i].studentId == e.studentId && 
           enrollments[i].courseId == e.courseId) {
            cout << "Student already enrolled in this course!\n";
            return;
        }
    }
    
    cout << "Semester (e.g., Fall2024): ";
    EnterString(e.semester);
    cout << "Year: ";
    EnterInt(e.year);
    
    enrollments[enrollmentCount++] = e;
    cout << "Student enrolled successfully!\n";
}

void dropCourse() {
    int studentId, courseId;
    cout << "Enter Student ID: ";
    EnterInt(studentId);
    cout << "Enter Course ID: ";
    EnterInt(courseId);
    
    int index = -1;
    for(int i = 0; i < enrollmentCount; i++) {
        if(enrollments[i].studentId == studentId && 
           enrollments[i].courseId == courseId) {
            index = i;
            break;
        }
    }
    
    if(index == -1) {
        cout << "Enrollment not found!\n";
        return;
    }
    
    for(int i = index; i < enrollmentCount - 1; i++) {
        enrollments[i] = enrollments[i + 1];
    }
    enrollmentCount--;
    
    for(int i = 0; i < assessmentCount; i++) {
        if(assessments[i].studentId == studentId && 
           assessments[i].courseId == courseId) {
            for(int j = i; j < assessmentCount - 1; j++) {
                assessments[j] = assessments[j + 1];
            }
            assessmentCount--;
            break;
        }
    }
    
    cout << "Course dropped successfully!\n";
}

void displayEnrollments() {
    if(enrollmentCount == 0) {
        cout << "\nNo enrollments found!\n";
        return;
    }
    
    cout << "\n" << string(100, '=') << endl;
    cout << left 
         << setw(12) << "Student ID"
         << setw(25) << "Student Name"
         << setw(12) << "Course ID"
         << setw(30) << "Course Name"
         << setw(15) << "Semester" << endl;
    cout << string(100, '=') << endl;
    
    for(int i = 0; i < enrollmentCount; i++) {
        char studentName[MAX_NAME_LEN] = "Unknown";
        for(int j = 0; j < studentCount; j++) {
            if(students[j].id == enrollments[i].studentId) {
                copy(studentName, students[j].name);
                break;
            }
        }
        
        char courseName[MAX_NAME_LEN] = "Unknown";
        for(int j = 0; j < courseCount; j++) {
            if(courses[j].id == enrollments[i].courseId) {
                copy(courseName, courses[j].name);
                break;
            }
        }
        
        cout << left 
             << setw(12) << enrollments[i].studentId
             << setw(25) << studentName
             << setw(12) << enrollments[i].courseId
             << setw(30) << courseName
             << setw(15) << enrollments[i].semester << endl;
    }
    cout << string(100, '=') << endl;
}

void displayStudentsInCourse() {
    int courseId;
    displayAllCourses();
    cout << "\nEnter Course ID: ";
    EnterInt(courseId);
    
    cout << "\n" << string(70, '=') << endl;
    cout << "Students Enrolled in Course ID: " << courseId << endl;
    cout << string(70, '=') << endl;
    cout << left 
         << setw(12) << "Student ID"
         << setw(35) << "Student Name"
         << setw(15) << "Semester" << endl;
    cout << string(70, '=') << endl;
    
    bool found = false;
    for(int i = 0; i < enrollmentCount; i++) {
        if(enrollments[i].courseId == courseId) {
            for(int j = 0; j < studentCount; j++) {
                if(students[j].id == enrollments[i].studentId) {
                    cout << left 
                         << setw(12) << students[j].id
                         << setw(35) << students[j].name
                         << setw(15) << enrollments[i].semester << endl;
                    found = true;
                    break;
                }
            }
        }
    }
    
    if(!found) {
        cout << "No students enrolled in this course.\n";
    }
    cout << string(70, '=') << endl;
}

void assessmentManagement() {
    int choice;
    do {
        cout << "\n--- ASSESSMENT & MARKS MANAGEMENT ---" << endl;
        cout << "1. Enter/Update Student Marks" << endl;
        cout << "2. Calculate Final Grade for Student" << endl;
        cout << "3. Display Student Report" << endl;
        cout << "4. Display Course Report" << endl;
        cout << "5. Back to Main Menu" << endl;
        cout << "Choice: ";
        
        if(!(cin >> choice)) {
            clearInputBuffer();
            cout << "Invalid input!\n";
            continue;
        }
        
        switch(choice) {
            case 1: enterMarks(); break;
            case 2: calculateFinalGrade(); break;
            case 3: displayStudentReport(); break;
            case 4: displayCourseReport(); break;
            case 5: break;
            default: cout << "Invalid choice!\n";
        }
    } while(choice != 5);
}

void enterMarks() {
    int studentId, courseId;
    
    displayAllStudents();
    cout << "\nEnter Student ID: ";
    EnterInt(studentId);
    
    bool studentExists = false;
    int studentIndex = -1;
    for(int i = 0; i < studentCount; i++) {
        if(students[i].id == studentId) {
            studentExists = true;
            studentIndex = i;
            break;
        }
    }
    if(!studentExists) {
        cout << "Student not found!\n";
        return;
    }
    
    displayAllCourses();
    cout << "Enter Course ID: ";
    EnterInt(courseId);
    
    int courseIndex = -1;
    for(int i = 0; i < courseCount; i++) {
        if(courses[i].id == courseId) {
            courseIndex = i;
            break;
        }
    }
    if(courseIndex == -1) {
        cout << "Course not found!\n";
        return;
    }
    
    bool enrolled = false;
    for(int i = 0; i < enrollmentCount; i++) {
        if(enrollments[i].studentId == studentId && 
           enrollments[i].courseId == courseId) {
            enrolled = true;
            break;
        }
    }
    
    if(!enrolled) {
        cout << "Student is not enrolled in this course!\n";
        cout << "Please enroll the student first.\n";
        return;
    }
    
    int assessmentIndex = -1;
    for(int i = 0; i < assessmentCount; i++) {
        if(assessments[i].studentId == studentId && 
           assessments[i].courseId == courseId) {
            assessmentIndex = i;
            break;
        }
    }
    
    if(assessmentIndex == -1 && assessmentCount < MAX_ASSESSMENTS) {
        assessmentIndex = assessmentCount;
        assessments[assessmentIndex].studentId = studentId;
        assessments[assessmentIndex].courseId = courseId;
        assessmentCount++;
    }
    
    cout << "\n--- Enter Marks for " << courses[courseIndex].name << " ---" << endl;
    cout << "Assignments (0-100): ";
    EnterDouble(assessments[assessmentIndex].assignments);
    cout << "Quizzes (0-100): ";
    EnterDouble(assessments[assessmentIndex].quizzes);
    cout << "Midterm Exam (0-100): ";
    EnterDouble(assessments[assessmentIndex].midterm);
    cout << "Final Exam (0-100): ";
    EnterDouble(assessments[assessmentIndex].finalExam);
    
    assessments[assessmentIndex].totalMarks = 
        (assessments[assessmentIndex].assignments * courses[courseIndex].weightageAssignments / 100) +
        (assessments[assessmentIndex].quizzes * courses[courseIndex].weightageQuizzes / 100) +
        (assessments[assessmentIndex].midterm * courses[courseIndex].weightageMidterm / 100) +
        (assessments[assessmentIndex].finalExam * courses[courseIndex].weightageFinal / 100);
    
    assessments[assessmentIndex].grade = calculateLetterGrade(assessments[assessmentIndex].totalMarks);
    
    cout << "\nMarks entered successfully!\n";
    cout << "Total Marks: " << assessments[assessmentIndex].totalMarks << "%" << endl;
    cout << "Grade: " << assessments[assessmentIndex].grade << endl;
}

void calculateFinalGrade() {
    int studentId, courseId;
    cout << "Enter Student ID: ";
    EnterInt(studentId);
    cout << "Enter Course ID: ";
    EnterInt(courseId);
    
    for(int i = 0; i < assessmentCount; i++) {
        if(assessments[i].studentId == studentId && 
           assessments[i].courseId == courseId) {
            
            for(int j = 0; j < courseCount; j++) {
                if(courses[j].id == courseId) {
                    assessments[i].totalMarks = 
                        (assessments[i].assignments * courses[j].weightageAssignments / 100) +
                        (assessments[i].quizzes * courses[j].weightageQuizzes / 100) +
                        (assessments[i].midterm * courses[j].weightageMidterm / 100) +
                        (assessments[i].finalExam * courses[j].weightageFinal / 100);
                    
                    assessments[i].grade = calculateLetterGrade(assessments[i].totalMarks);
                    
                    cout << "\nFinal Grade Calculated:\n";
                    cout << "Total Marks: " << assessments[i].totalMarks << "%\n";
                    cout << "Letter Grade: " << assessments[i].grade << endl;
                    return;
                }
            }
        }
    }
    cout << "No assessment record found for this student in this course!\n";
}

void displayStudentReport() {
    int studentId;
    displayAllStudents();
    cout << "\nEnter Student ID: ";
    EnterInt(studentId);
    
    char studentName[MAX_NAME_LEN] = "Unknown";
    int studentSemester = 0;
    for(int i = 0; i < studentCount; i++) {
        if(students[i].id == studentId) {
            copy(studentName, students[i].name);
            studentSemester = students[i].semester;
            break;
        }
    }
    
    cout << "\n" << string(90, '=') << endl;
    cout << "STUDENT GRADE REPORT" << endl;
    cout << string(90, '=') << endl;
    cout << "Student ID: " << studentId << endl;
    cout << "Student Name: " << studentName << endl;
    cout << "Semester: " << studentSemester << endl;
    cout << string(90, '-') << endl;
    cout << left 
         << setw(15) << "Course ID"
         << setw(35) << "Course Name"
         << right << setw(15) << "Total Marks"
         << setw(10) << "Grade" << endl;
    cout << string(90, '-') << endl;
    
    bool hasCourses = false;
    for(int i = 0; i < assessmentCount; i++) {
        if(assessments[i].studentId == studentId) {
            char courseName[MAX_NAME_LEN] = "Unknown";
            for(int j = 0; j < courseCount; j++) {
                if(courses[j].id == assessments[i].courseId) {
                    copy(courseName, courses[j].name);
                    break;
                }
            }
            
            cout << left << setw(15) << assessments[i].courseId
                 << left << setw(35) << courseName
                 << right << setw(15) << fixed << setprecision(2) << assessments[i].totalMarks
                 << setw(10) << assessments[i].grade << endl;
            hasCourses = true;
        }
    }
    
    if(!hasCourses) {
        cout << "No courses found for this student.\n";
    }
    cout << string(90, '=') << endl;
}

void displayCourseReport() {
    int courseId;
    displayAllCourses();
    cout << "\nEnter Course ID: ";
    EnterInt(courseId);
    
    char courseName[MAX_NAME_LEN] = "Unknown";
    for(int i = 0; i < courseCount; i++) {
        if(courses[i].id == courseId) {
            copy(courseName, courses[i].name);
            break;
        }
    }
    
    cout << "\n" << string(90, '=') << endl;
    cout << "COURSE PERFORMANCE REPORT" << endl;
    cout << string(90, '=') << endl;
    cout << "Course ID: " << courseId << endl;
    cout << "Course Name: " << courseName << endl;
    cout << string(90, '-') << endl;
    cout << left 
         << setw(15) << "Student ID"
         << setw(30) << "Student Name"
         << right << setw(15) << "Total Marks"
         << setw(10) << "Grade" << endl;
    cout << string(90, '-') << endl;
    
    bool hasStudents = false;
    for(int i = 0; i < assessmentCount; i++) {
        if(assessments[i].courseId == courseId) {
            char studentName[MAX_NAME_LEN] = "Unknown";
            for(int j = 0; j < studentCount; j++) {
                if(students[j].id == assessments[i].studentId) {
                    copy(studentName, students[j].name);
                    break;
                }
            }
            
            cout << left << setw(15) << assessments[i].studentId
                 << left << setw(30) << studentName
                 << right << setw(15) << fixed << setprecision(2) << assessments[i].totalMarks
                 << setw(10) << assessments[i].grade << endl;
            hasStudents = true;
        }
    }
    
    if(!hasStudents) {
        cout << "No students found for this course.\n";
    }
    cout << string(90, '=') << endl;
}

void generateReports() {
    int choice;
    do {
        cout << "\n--- REPORTS ---" << endl;
        cout << "1. Student Report" << endl;
        cout << "2. Course Report" << endl;
        cout << "3. Back to Main Menu" << endl;
        cout << "Choice: ";
        
        if(!(cin >> choice)) {
            clearInputBuffer();
            cout << "Invalid input!\n";
            continue;
        }
        
        switch(choice) {
            case 1: displayStudentReport(); break;
            case 2: displayCourseReport(); break;
            case 3: break;
            default: cout << "Invalid choice!\n";
        }
    } while(choice != 3);
}

void loadAllData() {
    ifstream studentFile(STUDENT_FILE);
    if(studentFile.is_open()) {
        char line[500];
        studentFile.getline(line, 500);
        while(studentFile.getline(line, 500) && studentCount < MAX_STUDENTS) {
            char* token = strtok(line, ",");
            if(token) students[studentCount].id = atoi(token);
            token = strtok(NULL, ",");
            if(token) copy(students[studentCount].name, token);
            token = strtok(NULL, ",");
            if(token) copy(students[studentCount].email, token);
            token = strtok(NULL, ",");
            if(token) copy(students[studentCount].department, token);
            token = strtok(NULL, ",");
            if(token) students[studentCount].semester = atoi(token);
            studentCount++;
        }
        studentFile.close();
        cout << "Loaded " << studentCount << " students.\n";
    }
    
    ifstream courseFile(COURSE_FILE);
    if(courseFile.is_open()) {
        char line[500];
        courseFile.getline(line, 500);
        while(courseFile.getline(line, 500) && courseCount < MAX_COURSES) {
            char* token = strtok(line, ",");
            if(token) courses[courseCount].id = atoi(token);
            token = strtok(NULL, ",");
            if(token) copy(courses[courseCount].code, token);
            token = strtok(NULL, ",");
            if(token) copy(courses[courseCount].name, token);
            token = strtok(NULL, ",");
            if(token) courses[courseCount].creditHours = atoi(token);
            token = strtok(NULL, ",");
            if(token) courses[courseCount].weightageAssignments = atof(token);
            token = strtok(NULL, ",");
            if(token) courses[courseCount].weightageQuizzes = atof(token);
            token = strtok(NULL, ",");
            if(token) courses[courseCount].weightageMidterm = atof(token);
            token = strtok(NULL, ",");
            if(token) courses[courseCount].weightageFinal = atof(token);
            courseCount++;
        }
        courseFile.close();
        cout << "Loaded " << courseCount << " courses.\n";
    }
    
    ifstream enrollmentFile(ENROLLMENT_FILE);
    if(enrollmentFile.is_open()) {
        char line[500];
        enrollmentFile.getline(line, 500);
        while(enrollmentFile.getline(line, 500) && enrollmentCount < MAX_ENROLLMENTS) {
            char* token = strtok(line, ",");
            if(token) enrollments[enrollmentCount].studentId = atoi(token);
            token = strtok(NULL, ",");
            if(token) enrollments[enrollmentCount].courseId = atoi(token);
            token = strtok(NULL, ",");
            if(token) copy(enrollments[enrollmentCount].semester, token);
            token = strtok(NULL, ",");
            if(token) enrollments[enrollmentCount].year = atoi(token);
            enrollmentCount++;
        }
        enrollmentFile.close();
        cout << "Loaded " << enrollmentCount << " enrollments.\n";
    }
    
    ifstream assessmentFile(ASSESSMENT_FILE);
    if(assessmentFile.is_open()) {
        char line[500];
        assessmentFile.getline(line, 500);
        while(assessmentFile.getline(line, 500) && assessmentCount < MAX_ASSESSMENTS) {
            char* token = strtok(line, ",");
            if(token) assessments[assessmentCount].studentId = atoi(token);
            token = strtok(NULL, ",");
            if(token) assessments[assessmentCount].courseId = atoi(token);
            token = strtok(NULL, ",");
            if(token) assessments[assessmentCount].assignments = atof(token);
            token = strtok(NULL, ",");
            if(token) assessments[assessmentCount].quizzes = atof(token);
            token = strtok(NULL, ",");
            if(token) assessments[assessmentCount].midterm = atof(token);
            token = strtok(NULL, ",");
            if(token) assessments[assessmentCount].finalExam = atof(token);
            token = strtok(NULL, ",");
            if(token) assessments[assessmentCount].totalMarks = atof(token);
            token = strtok(NULL, ",");
            if(token && token[0]) assessments[assessmentCount].grade = token[0];
            assessmentCount++;
        }
        assessmentFile.close();
        cout << "Loaded " << assessmentCount << " assessments.\n";
    }
}

void saveAllData() {
    ofstream studentFile(STUDENT_FILE);
    if(studentFile.is_open()) {
        studentFile << "ID,Name,Email,Department,Semester\n";
        for(int i = 0; i < studentCount; i++) {
            studentFile << students[i].id << ","
                       << students[i].name << ","
                       << students[i].email << ","
                       << students[i].department << ","
                       << students[i].semester << "\n";
        }
        studentFile.close();
        cout << "Students saved to " << STUDENT_FILE << endl;
    }
    
    ofstream courseFile(COURSE_FILE);
    if(courseFile.is_open()) {
        courseFile << "ID,Code,Name,CreditHours,WeightAssign,WeightQuiz,WeightMid,WeightFinal\n";
        for(int i = 0; i < courseCount; i++) {
            courseFile << courses[i].id << ","
                       << courses[i].code << ","
                       << courses[i].name << ","
                       << courses[i].creditHours << ","
                       << courses[i].weightageAssignments << ","
                       << courses[i].weightageQuizzes << ","
                       << courses[i].weightageMidterm << ","
                       << courses[i].weightageFinal << "\n";
        }
        courseFile.close();
        cout << "Courses saved to " << COURSE_FILE << endl;
    }
    
    ofstream enrollmentFile(ENROLLMENT_FILE);
    if(enrollmentFile.is_open()) {
        enrollmentFile << "StudentID,CourseID,Semester,Year\n";
        for(int i = 0; i < enrollmentCount; i++) {
            enrollmentFile << enrollments[i].studentId << ","
                           << enrollments[i].courseId << ","
                           << enrollments[i].semester << ","
                           << enrollments[i].year << "\n";
        }
        enrollmentFile.close();
        cout << "Enrollments saved to " << ENROLLMENT_FILE << endl;
    }
    
    ofstream assessmentFile(ASSESSMENT_FILE);
    if(assessmentFile.is_open()) {
        assessmentFile << "StudentID,CourseID,Assignments,Quizzes,Midterm,FinalExam,TotalMarks,Grade\n";
        for(int i = 0; i < assessmentCount; i++) {
            assessmentFile << assessments[i].studentId << ","
                           << assessments[i].courseId << ","
                           << assessments[i].assignments << ","
                           << assessments[i].quizzes << ","
                           << assessments[i].midterm << ","
                           << assessments[i].finalExam << ","
                           << assessments[i].totalMarks << ","
                           << assessments[i].grade << "\n";
        }
        assessmentFile.close();
        cout << "Assessments saved to " << ASSESSMENT_FILE << endl;
    }
}

void copy(char* dest, const char* src) {
    int i = 0;
    while(src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

bool compare(const char* str1, const char* str2) {
    int i = 0;
    while(str1[i] != '\0' && str2[i] != '\0' && str1[i] == str2[i]) {
        i++;
    }
    return str1[i] == '\0' && str2[i] == '\0';
}

void EnterString(char* arr) {
    cin.ignore();
    cin.getline(arr, MAX_NAME_LEN);
}

void EnterInt(int& value) {
    while(!(cin >> value)) {
        clearInputBuffer();
        cout << "Invalid input! Please enter a number: ";
    }
}

void EnterDouble(double& value) {
    while(!(cin >> value)) {
        clearInputBuffer();
        cout << "Invalid input! Please enter a number: ";
    }
}

char calculateLetterGrade(double marks) {
    if(marks >= 90) return 'A';
    else if(marks >= 80) return 'B';
    else if(marks >= 70) return 'C';
    else if(marks >= 60) return 'D';
    else return 'F';
}