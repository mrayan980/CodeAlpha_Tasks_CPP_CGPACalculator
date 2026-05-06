#include <iostream>
#include <iomanip>
#include <string>

using namespace std;
// Structure to store individual course data
struct Course {
    string name;
    double grade;        // Numeric grade (0 - 100)
    double creditHours;
    double gradePoints;  // grade_points_per_unit * creditHours
};
// Convert numeric grade (0-100) to grade points (4.0 scale)
double numericToPoints(double grade) {
    if (grade >= 97) return 4.0; // A+
    if (grade >= 93) return 4.0; // A
    if (grade >= 90) return 3.7; // A-
    if (grade >= 87) return 3.3; // B+
    if (grade >= 83) return 3.0; // B
    if (grade >= 80) return 2.7; // B-
    if (grade >= 77) return 2.3; // C+
    if (grade >= 73) return 2.0; // C
    if (grade >= 70) return 1.7; // C-
    if (grade >= 67) return 1.3; // D+
    if (grade >= 60) return 1.0; // D
    return 0.0;                  // F
}

// Convert numeric grade to letter grade string
string numericToLetter(double grade) {
    if (grade >= 97) return "A+";
    if (grade >= 93) return "A";
    if (grade >= 90) return "A-";
    if (grade >= 87) return "B+";
    if (grade >= 83) return "B";
    if (grade >= 80) return "B-";
    if (grade >= 77) return "C+";
    if (grade >= 73) return "C";
    if (grade >= 70) return "C-";
    if (grade >= 67) return "D+";
    if (grade >= 60) return "D";
    return "F";
}

void printLine(int width = 65) {
    for (int i = 0; i < width; i++) cout << '-';
    cout << endl;
}

int main() {
    const int MAX_SEMESTERS = 10;
    const int MAX_COURSES = 20;

    // 2D array to hold courses: [semester][course]
    Course courses[MAX_SEMESTERS][MAX_COURSES];
    int    coursesPerSemester[MAX_SEMESTERS] = { 0 };
    int    numSemesters = 0;

    double overallTotalCredits = 0.0;
    double overallTotalGradePoints = 0.0;

    cout << "============================================\n";
    cout << "         CGPA CALCULATOR - CodeAlpha        \n";
    cout << "============================================\n";

    cout << "Enter number of semesters: ";
    cin >> numSemesters;

    if (numSemesters < 1 || numSemesters > MAX_SEMESTERS) {
        cout << "Invalid number of semesters. Must be between 1 and " << MAX_SEMESTERS << ".\n";
        return 1;
    }

    // ── Input Phase ──────────────────────────────────────
    for (int s = 0; s < numSemesters; s++) {
        cout << "\n========================================\n";
        cout << "          SEMESTER " << (s + 1) << " DETAILS\n";
        cout << "========================================\n";

        cout << "Enter number of courses in Semester " << (s + 1) << ": ";
        cin >> coursesPerSemester[s];

        if (coursesPerSemester[s] < 1 || coursesPerSemester[s] > MAX_COURSES) {
            cout << "Invalid number of courses. Must be between 1 and " << MAX_COURSES << ".\n";
            return 1;
        }

        for (int c = 0; c < coursesPerSemester[s]; c++) {
            cout << "\n  Course " << (c + 1) << ":\n";

            cout << "    Name         : ";
            cin.ignore();
            getline(cin, courses[s][c].name);

            cout << "    Credit Hours : ";
            cin >> courses[s][c].creditHours;

            cout << "    Grade (0-100): ";
            cin >> courses[s][c].grade;

            // Compute weighted grade points for this course
            double gp = numericToPoints(courses[s][c].grade);
            courses[s][c].gradePoints = gp * courses[s][c].creditHours;
        }
    }

    // ── Results Phase ─────────────────────────────────────
    cout << "\n\n============================================\n";
    cout << "               RESULTS SUMMARY              \n";
    cout << "============================================\n";

    for (int s = 0; s < numSemesters; s++) {
        double semCredits = 0.0;
        double semGradePoints = 0.0;

        cout << "\n  SEMESTER " << (s + 1) << "\n";
        printLine();
        cout << left
            << setw(22) << "Course"
            << setw(9) << "Credits"
            << setw(9) << "Grade"
            << setw(7) << "Letter"
            << setw(9) << "GPA"
            << setw(10) << "Weighted"
            << "\n";
        printLine();

        for (int c = 0; c < coursesPerSemester[s]; c++) {
            double gp = numericToPoints(courses[s][c].grade);
            string letter = numericToLetter(courses[s][c].grade);

            cout << left
                << setw(22) << courses[s][c].name
                << setw(9) << fixed << setprecision(1) << courses[s][c].creditHours
                << setw(9) << fixed << setprecision(1) << courses[s][c].grade
                << setw(7) << letter
                << setw(9) << fixed << setprecision(2) << gp
                << setw(10) << fixed << setprecision(2) << courses[s][c].gradePoints
                << "\n";

            semCredits += courses[s][c].creditHours;
            semGradePoints += courses[s][c].gradePoints;
        }

        printLine();

        double semGPA = (semCredits > 0) ? (semGradePoints / semCredits) : 0.0;

        cout << right << setw(40) << "Total Credits   : " << fixed << setprecision(1) << semCredits << "\n";
        cout << right << setw(40) << "Total Grade Pts : " << fixed << setprecision(2) << semGradePoints << "\n";
        cout << right << setw(40) << "Semester GPA    : " << fixed << setprecision(2) << semGPA << "\n";

        overallTotalCredits += semCredits;
        overallTotalGradePoints += semGradePoints;
    }

    // ── CGPA ──────────────────────────────────────────────
    double cgpa = (overallTotalCredits > 0)
        ? (overallTotalGradePoints / overallTotalCredits)
        : 0.0;

    cout << "\n============================================\n";
    cout << "  Overall Total Credits   : " << fixed << setprecision(1) << overallTotalCredits << "\n";
    cout << "  Overall Total Grade Pts : " << fixed << setprecision(2) << overallTotalGradePoints << "\n";
    cout << "  *** CGPA               : " << fixed << setprecision(2) << cgpa << " / 4.00 ***\n";
    cout << "============================================\n";

    return 0;
}