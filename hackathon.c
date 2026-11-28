#include <stdio.h>
#include <string.h>
#define MAX 100

// Different structures for different student details
struct Personal {
    int rollNo, age, semester;
    char name[50], gender, course[30];
};
struct Academic {
    int rollNo;
    float marks[5];
};
struct Attendance {
    int rollNo, totalClasses, attendedClasses;
};
struct Result {
    int rollNo;
    float total, percentage;
    char grade;
};
struct Fees {
    int rollNo;
    float totalFees, paidFees, balance;
};
// Union stores either phone or email, not both
union Contact {
    char phone[15];
    char email[50];
};
struct ContactRecord {
    int rollNo, type;
    union Contact details;
};

struct Personal personal[MAX];
struct Academic academic[MAX];
struct Attendance attendance[MAX];
struct Result result[MAX];
struct Fees fees[MAX];
struct ContactRecord contact[MAX];
int personalCount = 0, academicCount = 0, attendanceCount = 0;
int resultCount = 0, feesCount = 0, contactCount = 0;

// Finds a record by roll number in the selected section
int findRecord(int section, int roll) {
    int i;
    switch (section) {
        case 1:
            for (i = 0; i < personalCount; i++)
                if (personal[i].rollNo == roll) return i;
            break;
        case 2:
            for (i = 0; i < academicCount; i++)
                if (academic[i].rollNo == roll) return i;
            break;
        case 3:
            for (i = 0; i < attendanceCount; i++)
                if (attendance[i].rollNo == roll) return i;
            break;
        case 4:
            for (i = 0; i < resultCount; i++)
                if (result[i].rollNo == roll) return i;
            break;
        case 5:
            for (i = 0; i < feesCount; i++)
                if (fees[i].rollNo == roll) return i;
            break;
        case 6:
            for (i = 0; i < contactCount; i++)
                if (contact[i].rollNo == roll) return i;
            break;
    }
    return -1;
}

// Displays the details of one record
void showRecord(int section, int i) {
    int j;
    switch (section) {
        case 1:
            printf("Roll No: %d\n", personal[i].rollNo);
            printf("Name: %s\n", personal[i].name);
            printf("Age: %d\n", personal[i].age);
            printf("Gender: %c\n", personal[i].gender);
            printf("Course: %s\n", personal[i].course);
            printf("Semester: %d\n", personal[i].semester);
            break;
        case 2:
            printf("Roll No: %d\n", academic[i].rollNo);
            for (j = 0; j < 5; j++)
                printf("Subject %d Marks: %.2f\n", j + 1, academic[i].marks[j]);
            break;
        case 3:
            printf("Roll No: %d\n", attendance[i].rollNo);
            printf("Total Classes: %d\n", attendance[i].totalClasses);
            printf("Attended Classes: %d\n", attendance[i].attendedClasses);
            break;
        case 4:
            printf("Roll No: %d\n", result[i].rollNo);
            printf("Total Marks: %.2f / 500\n", result[i].total);
            printf("Percentage: %.2f%%\n", result[i].percentage);
            printf("Grade: %c\n", result[i].grade);
            break;
        case 5:
            printf("Roll No: %d\n", fees[i].rollNo);
            printf("Total Fees: %.2f\n", fees[i].totalFees);
            printf("Paid Fees: %.2f\n", fees[i].paidFees);
            printf("Balance: %.2f\n", fees[i].balance);
            break;
        case 6:
            printf("Roll No: %d\n", contact[i].rollNo);
            if (contact[i].type == 1)
                printf("Phone: %s\n", contact[i].details.phone);
            else
                printf("Email: %s\n", contact[i].details.email);
            break;
    }
}

// Input functions for each structure
void addPersonal() {
    int roll, i;
    if (personalCount >= MAX) { printf("Records full!\n"); return; }
    printf("Enter Roll Number: "); scanf("%d", &roll);
    if (roll <= 0 || findRecord(1, roll) != -1) { printf("Invalid or duplicate roll number.\n"); return; }
    i = personalCount;
    personal[i].rollNo = roll;
    printf("Enter Name: "); scanf(" %49[^\n]", personal[i].name);
    printf("Enter Age: "); scanf("%d", &personal[i].age);
    printf("Enter Gender (M/F/O): "); scanf(" %c", &personal[i].gender);
    printf("Enter Course: "); scanf(" %29[^\n]", personal[i].course);
    printf("Enter Semester: "); scanf("%d", &personal[i].semester);
    personalCount++;
    printf("Personal details saved.\n");
}
void addAcademic() {
    int roll, i, j;
    if (academicCount >= MAX) { printf("Records full!\n"); return; }
    printf("Enter Roll Number: "); scanf("%d", &roll);
    if (findRecord(1, roll) == -1) { printf("Add personal details first.\n"); return; }
    if (findRecord(2, roll) != -1) { printf("Academic record already exists.\n"); return; }
    i = academicCount;
    academic[i].rollNo = roll;
    for (j = 0; j < 5; j++) {
        do {
            printf("Enter Subject %d Marks (0-100): ", j + 1);
            scanf("%f", &academic[i].marks[j]);
        } while (academic[i].marks[j] < 0 || academic[i].marks[j] > 100);
    }
    academicCount++;
    printf("Academic details saved.\n");
}
void addAttendance() {
    int roll, i, total, attended;
    if (attendanceCount >= MAX) { printf("Records full!\n"); return; }
    printf("Enter Roll Number: "); scanf("%d", &roll);
    if (findRecord(1, roll) == -1) { printf("Add personal details first.\n"); return; }
    if (findRecord(3, roll) != -1) { printf("Attendance record already exists.\n"); return; }
    printf("Enter Total Classes: "); scanf("%d", &total);
    printf("Enter Attended Classes: "); scanf("%d", &attended);
    if (total <= 0 || attended < 0 || attended > total) { printf("Invalid attendance.\n"); return; }
    i = attendanceCount;
    attendance[i].rollNo = roll;
    attendance[i].totalClasses = total;
    attendance[i].attendedClasses = attended;
    attendanceCount++;
    printf("Attendance saved.\n");
}
void addResult() {
    int roll, i, j, a;
    float total = 0, percentage;
    if (resultCount >= MAX) { printf("Records full!\n"); return; }
    printf("Enter Roll Number: "); scanf("%d", &roll);
    a = findRecord(2, roll);
    if (a == -1) { printf("Add academic details first.\n"); return; }
    if (findRecord(4, roll) != -1) { printf("Result already exists. Use Update.\n"); return; }
    for (j = 0; j < 5; j++) total += academic[a].marks[j];
    percentage = total / 5;
    i = resultCount;
    result[i].rollNo = roll;
    result[i].total = total;
    result[i].percentage = percentage;
    if (percentage >= 90) result[i].grade = 'A';
    else if (percentage >= 75) result[i].grade = 'B';
    else if (percentage >= 60) result[i].grade = 'C';
    else if (percentage >= 40) result[i].grade = 'D';
    else result[i].grade = 'F';
    resultCount++;
    printf("Result calculated.\n");
    showRecord(4, i);
}
void addFees() {
    int roll, i;
    float total, paid;
    if (feesCount >= MAX) { printf("Records full!\n"); return; }
    printf("Enter Roll Number: "); scanf("%d", &roll);
    if (findRecord(1, roll) == -1) { printf("Add personal details first.\n"); return; }
    if (findRecord(5, roll) != -1) { printf("Fee record already exists.\n"); return; }
    printf("Enter Total Fees: "); scanf("%f", &total);
    printf("Enter Paid Fees: "); scanf("%f", &paid);
    if (total < 0 || paid < 0 || paid > total) { printf("Invalid fee amount.\n"); return; }
    i = feesCount;
    fees[i].rollNo = roll;
    fees[i].totalFees = total;
    fees[i].paidFees = paid;
    fees[i].balance = total - paid;
    feesCount++;
    printf("Fee details saved.\n");
}
void addContact() {
    int roll, i, type;
    if (contactCount >= MAX) { printf("Records full!\n"); return; }
    printf("Enter Roll Number: "); scanf("%d", &roll);
    if (findRecord(1, roll) == -1) { printf("Add personal details first.\n"); return; }
    if (findRecord(6, roll) != -1) { printf("Contact already exists.\n"); return; }
    printf("1. Phone\n2. Email\nEnter choice: "); scanf("%d", &type);
    if (type != 1 && type != 2) { printf("Invalid choice.\n"); return; }
    i = contactCount;
    contact[i].rollNo = roll;
    contact[i].type = type;
    if (type == 1) {
        printf("Enter Phone: "); scanf("%14s", contact[i].details.phone);
    } else {
        printf("Enter Email: "); scanf("%49s", contact[i].details.email);
    }
    contactCount++;
    printf("Contact details saved.\n");
}

// Insert submenu
void insertStudent() {
    int choice;
    do {
        printf("\n--- INSERT STUDENT RECORD ---\n");
        printf("1. Personal\n2. Academic\n3. Attendance\n4. Result\n5. Fees\n6. Contact\n0. Back\n");
        printf("Enter Choice: "); scanf("%d", &choice);
        switch (choice) {
            case 1: addPersonal(); break;
            case 2: addAcademic(); break;
            case 3: addAttendance(); break;
            case 4: addResult(); break;
            case 5: addFees(); break;
            case 6: addContact(); break;
            case 0: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);
}

// Choose a section for display, search, update or delete
int chooseSection() {
    int choice;
    printf("\n1. Personal\n2. Academic\n3. Attendance\n4. Result\n5. Fees\n6. Contact\n0. Back\n");
    printf("Choose Section: "); scanf("%d", &choice);
    return choice;
}
int recordCount(int section) {
    switch (section) {
        case 1: return personalCount;
        case 2: return academicCount;
        case 3: return attendanceCount;
        case 4: return resultCount;
        case 5: return feesCount;
        case 6: return contactCount;
    }
    return 0;
}
void displayStudents() {
    int section, i;
    do {
        printf("\n--- DISPLAY RECORDS ---\n");
        section = chooseSection();
        if (section == 0) break;
        if (section < 1 || section > 6) { printf("Invalid choice.\n"); continue; }
        if (recordCount(section) == 0) { printf("No records found.\n"); continue; }
        for (i = 0; i < recordCount(section); i++) {
            printf("\nStudent Record %d\n", i + 1);
            showRecord(section, i);
        }
    } while (section != 0);
}
void searchStudent() {
    int section, roll, i;
    do {
        printf("\n--- SEARCH RECORD ---\n");
        section = chooseSection();
        if (section == 0) break;
        if (section < 1 || section > 6) { printf("Invalid choice.\n"); continue; }
        printf("Enter Roll Number: "); scanf("%d", &roll);
        i = findRecord(section, roll);
        if (i == -1) printf("Record not found.\n");
        else showRecord(section, i);
    } while (section != 0);
}

// Re-enter details in an existing record
void updateStudent() {
    int section, roll, i, j, a;
    float total;
    do {
        printf("\n--- UPDATE RECORD ---\n");
        section = chooseSection();
        if (section == 0) break;
        if (section < 1 || section > 6) { printf("Invalid choice.\n"); continue; }
        printf("Enter Roll Number: "); scanf("%d", &roll);
        i = findRecord(section, roll);
        if (i == -1) { printf("Record not found.\n"); continue; }
        switch (section) {
            case 1:
                printf("Enter New Name: "); scanf(" %49[^\n]", personal[i].name);
                printf("Enter New Age: "); scanf("%d", &personal[i].age);
                printf("Enter New Gender: "); scanf(" %c", &personal[i].gender);
                printf("Enter New Course: "); scanf(" %29[^\n]", personal[i].course);
                printf("Enter New Semester: "); scanf("%d", &personal[i].semester);
                break;
            case 2:
                for (j = 0; j < 5; j++) {
                    do {
                        printf("Enter New Marks for Subject %d: ", j + 1);
                        scanf("%f", &academic[i].marks[j]);
                    } while (academic[i].marks[j] < 0 || academic[i].marks[j] > 100);
                }
                // Recalculate an existing result after marks change
                a = findRecord(4, roll);
                if (a != -1) {
                    total = 0;
                    for (j = 0; j < 5; j++) total += academic[i].marks[j];
                    result[a].total = total;
                    result[a].percentage = total / 5;
                    if (result[a].percentage >= 90) result[a].grade = 'A';
                    else if (result[a].percentage >= 75) result[a].grade = 'B';
                    else if (result[a].percentage >= 60) result[a].grade = 'C';
                    else if (result[a].percentage >= 40) result[a].grade = 'D';
                    else result[a].grade = 'F';
                }
                break;
            case 3:
                printf("Enter New Total Classes: "); scanf("%d", &attendance[i].totalClasses);
                printf("Enter New Attended Classes: "); scanf("%d", &attendance[i].attendedClasses);
                if (attendance[i].totalClasses <= 0 || attendance[i].attendedClasses < 0 ||
                    attendance[i].attendedClasses > attendance[i].totalClasses)
                    printf("Warning: Invalid attendance values.\n");
                break;
            case 4:
                a = findRecord(2, roll);
                if (a == -1) { printf("Academic record missing.\n"); continue; }
                total = 0;
                for (j = 0; j < 5; j++) total += academic[a].marks[j];
                result[i].total = total;
                result[i].percentage = total / 5;
                if (result[i].percentage >= 90) result[i].grade = 'A';
                else if (result[i].percentage >= 75) result[i].grade = 'B';
                else if (result[i].percentage >= 60) result[i].grade = 'C';
                else if (result[i].percentage >= 40) result[i].grade = 'D';
                else result[i].grade = 'F';
                break;
            case 5:
                printf("Enter New Total Fees: "); scanf("%f", &fees[i].totalFees);
                printf("Enter New Paid Fees: "); scanf("%f", &fees[i].paidFees);
                if (fees[i].totalFees < 0 || fees[i].paidFees < 0 || fees[i].paidFees > fees[i].totalFees) {
                    printf("Invalid fee values.\n");
                    continue;
                }
                fees[i].balance = fees[i].totalFees - fees[i].paidFees;
                break;
            case 6:
                printf("1. Phone\n2. Email\nEnter choice: "); scanf("%d", &contact[i].type);
                if (contact[i].type == 1) {
                    printf("Enter New Phone: "); scanf("%14s", contact[i].details.phone);
                } else if (contact[i].type == 2) {
                    printf("Enter New Email: "); scanf("%49s", contact[i].details.email);
                } else {
                    printf("Invalid contact type.\n");
                    continue;
                }
                break;
        }
        printf("Record updated.\n");
    } while (section != 0);
}

// Deletes one section record; personal deletion removes all sections for that roll
void removeRecord(int section, int roll) {
    int i = findRecord(section, roll), j;
    if (i == -1) return;
    switch (section) {
        case 1:
            for (j = i; j < personalCount - 1; j++) personal[j] = personal[j + 1];
            personalCount--;
            break;
        case 2:
            for (j = i; j < academicCount - 1; j++) academic[j] = academic[j + 1];
            academicCount--;
            break;
        case 3:
            for (j = i; j < attendanceCount - 1; j++) attendance[j] = attendance[j + 1];
            attendanceCount--;
            break;
        case 4:
            for (j = i; j < resultCount - 1; j++) result[j] = result[j + 1];
            resultCount--;
            break;
        case 5:
            for (j = i; j < feesCount - 1; j++) fees[j] = fees[j + 1];
            feesCount--;
            break;
        case 6:
            for (j = i; j < contactCount - 1; j++) contact[j] = contact[j + 1];
            contactCount--;
            break;
    }
}
void deleteStudent() {
    int section, roll, i, confirm;
    do {
        printf("\n--- DELETE RECORD ---\n");
        section = chooseSection();
        if (section == 0) break;
        if (section < 1 || section > 6) { printf("Invalid choice.\n"); continue; }
        printf("Enter Roll Number: "); scanf("%d", &roll);
        i = findRecord(section, roll);
        if (i == -1) { printf("Record not found.\n"); continue; }
        showRecord(section, i);
        printf("Delete this record? (1 = Yes, 0 = No): "); scanf("%d", &confirm);
        if (confirm != 1) { printf("Deletion cancelled.\n"); continue; }
        if (section == 1) {
            // Remove all records belonging to this student
            for (i = 1; i <= 6; i++) removeRecord(i, roll);
        } else {
            removeRecord(section, roll);
            // Result depends on academic marks
            if (section == 2) removeRecord(4, roll);
        }
        printf("Record deleted successfully.\n");
    } while (section != 0);
}

int main() {
    int choice;
    printf("========================================================C GROUP PROJECT BATCH 11 ===================================================================\n");
    printf("======================================== STUDENT MANAGEMENT AND RESULT ANALYSIS SYSTEM (MENU BASED)=================================================\n");
    printf("===========================================================Presented by INTEGRA======================================================================\n");
    printf("=======================================================AASTHA TAYAL 590032007 BATCH 11==============================================================\n");
    printf("=======================================================VARNIT AGARWAL 590031982 BATCH 11============================================================\n");
    printf("=====================================================SANIDHYA SRIVASTAVA 590033352 BATCH 11=========================================================\n");
    printf("=======================================================HOPE YOU LIKE OUR PROJECT!===================================================================\n");
    do {
        printf("\n========== MAIN MENU ==========\n");
        printf("1. Insert Student Record\n");
        printf("2. Display Student Records\n");
        printf("3. Search Student\n");
        printf("4. Update Student Details\n");
        printf("5. Delete Student Record\n");
        printf("0. Exit\n");
        printf("Enter Choice: "); scanf("%d", &choice);
        switch (choice) {
            case 1: insertStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 0: printf("THANK YOU FOR RUNNING THE PROGRAM! GOODBYE! \n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);
    return 0;
}
