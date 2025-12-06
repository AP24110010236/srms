#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STUDENT_FILE "students.txt"
#define CREDENTIAL_FILE "credentials.txt"

struct student {
    int roll;
    char name[50];
    float marks;
};

char currentRole[10];
char currentUser[50];

/* Function declarations */
int loginSystem();
void signupSystem();
void mainMenu();
void adminMenu();
void staffMenu();

void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void deleteStudent();

int main() {
    int choice;
    printf("\n========== STUDENT MANAGEMENT SYSTEM ==========\n");
    printf("1. Login\n");
    printf("2. Signup\n");
    printf("3. Exit\n");
    printf("Enter Choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        if (loginSystem()) {
            mainMenu();
        } else {
            printf("\nLogin Failed. Exiting...\n");
        }
    } else if (choice == 2) {
        signupSystem();
        printf("\nPlease restart the program to login.\n");
    } else if (choice == 3) {
        printf("Exiting...\n");
    } else {
        printf("Invalid choice!\n");
    }
    return 0;
}

/* LOGIN SYSTEM */
int loginSystem() {
    char username[20], password[20];
    char fileUser[20], filePass[20], fileRole[10];

    printf("\n========== LOGIN SCREEN ==========\n");
    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);

    FILE *fp = fopen(CREDENTIAL_FILE, "r");
    if (!fp) {
        printf("Error: credentials.txt not found!\n");
        return 0;
    }

    while (fscanf(fp, "%s %s %s", fileUser, filePass, fileRole) == 3) {
        if (strcmp(username, fileUser) == 0 &&
            strcmp(password, filePass) == 0) {

            strcpy(currentUser, fileUser);
            strcpy(currentRole, fileRole);
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

/* SIGNUP SYSTEM */
void signupSystem() {
    char username[20], password[20], role[10];
    char fileUser[20];
    int userExists = 0;

    printf("\n========== SIGNUP SCREEN ==========\n");
    printf("Enter Username: ");
    scanf("%s", username);

    /* Check if username already exists */
    FILE *fp = fopen(CREDENTIAL_FILE, "r");
    if (fp) {
        char filePass[20], fileRole[10];
        while (fscanf(fp, "%s %s %s", fileUser, filePass, fileRole) == 3) {
            if (strcmp(username, fileUser) == 0) {
                userExists = 1;
                break;
            }
        }
        fclose(fp);
    }

    if (userExists) {
        printf("Username already exists! Please try a different username.\n");
        return;
    }

    printf("Enter Password: ");
    scanf("%s", password);
    printf("Enter Role (ADMIN/STAFF): ");
    scanf("%s", role);

    /* Validate role */
    if (strcmp(role, "ADMIN") != 0 && strcmp(role, "STAFF") != 0) {
        printf("Invalid Role! Please use ADMIN or STAFF.\n");
        return;
    }

    /* Append new user to credentials file */
    fp = fopen(CREDENTIAL_FILE, "a");
    if (!fp) {
        printf("Error: Could not open credentials file!\n");
        return;
    }

    fprintf(fp, "%s %s %s\n", username, password, role);
    fclose(fp);

    printf("Signup Successful! You can now login.\n");
}

/* MAIN MENU */
void mainMenu() {
    if (strcmp(currentRole, "ADMIN") == 0)
        adminMenu();
    else if (strcmp(currentRole, "STAFF") == 0)
        staffMenu();
    else
        printf("Invalid Role!\n");
}

/* ADMIN MENU */
void adminMenu() {
    int choice;
    do {
        printf("\n========= ADMIN MENU =========\n");
        printf("1. Add New Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Logout\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1: addStudent(); break;
        case 2: displayStudents(); break;
        case 3: searchStudent(); break;
        case 4: updateStudent(); break;
        case 5: deleteStudent(); break;
        case 6: printf("Logging out...\n"); break;
        default: printf("Invalid choice!\n");
        }
    } while (choice != 6);
}

/* STAFF MENU */
void staffMenu() {
    int choice;
    do {
        printf("\n========= STAFF MENU =========\n");
        printf("1. Display All Students\n");
        printf("2. Search Student\n");
        printf("3. Logout\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1: displayStudents(); break;
        case 2: searchStudent(); break;
        case 3: printf("Logging out...\n"); break;
        default: printf("Invalid choice!\n");
        }
    } while (choice != 3);
}

/* ADD STUDENT */
void addStudent() {
    struct student s;
    FILE *fp = fopen(STUDENT_FILE, "a");

    if (!fp) {
        printf("File Error!\n");
        return;
    }

    printf("Enter Roll No: ");
    scanf("%d", &s.roll);
    printf("Enter Name: ");
    scanf("%s", s.name);
    printf("Enter Marks: ");
    scanf("%f", &s.marks);

    fprintf(fp, "%d %s %.2f\n", s.roll, s.name, s.marks);
    fclose(fp);

    printf("Student Added Successfully!\n");
}

/* DISPLAY STUDENTS */
void displayStudents() {
    struct student s;
    FILE *fp = fopen(STUDENT_FILE, "r");

    if (!fp) {
        printf("No Records Found!\n");
        return;
    }

    printf("\nRoll\tName\tMarks\n");
    while (fscanf(fp, "%d %s %f", &s.roll, s.name, &s.marks) != EOF) {
        printf("%d\t%s\t%.2f\n", s.roll, s.name, s.marks);
    }
    fclose(fp);
}

/* SEARCH STUDENT */
void searchStudent() {
    struct student s;
    int roll, found = 0;
    FILE *fp = fopen(STUDENT_FILE, "r");

    if (!fp) {
        printf("File Error!\n");
        return;
    }

    printf("Enter Roll No to search: ");
    scanf("%d", &roll);

    while (fscanf(fp, "%d %s %f", &s.roll, s.name, &s.marks) != EOF) {
        if (s.roll == roll) {
            printf("Found: %d %s %.2f\n", s.roll, s.name, s.marks);
            found = 1;
            break;
        }
    }
    if (!found)
        printf("Student Not Found!\n");

    fclose(fp);
}

/* UPDATE STUDENT */
void updateStudent() {
    struct student s;
    int roll, found = 0;
    FILE *fp = fopen(STUDENT_FILE, "r");
    FILE *temp = fopen("temp.txt", "w");

    printf("Enter Roll No to update: ");
    scanf("%d", &roll);

    while (fscanf(fp, "%d %s %f", &s.roll, s.name, &s.marks) != EOF) {
        if (s.roll == roll) {
            printf("Enter New Name & Marks: ");
            scanf("%s %f", s.name, &s.marks);
            found = 1;
        }
        fprintf(temp, "%d %s %.2f\n", s.roll, s.name, s.marks);
    }

    fclose(fp);
    fclose(temp);

    remove(STUDENT_FILE);
    rename("temp.txt", STUDENT_FILE);

    if (found)
        printf("Record Updated Successfully!\n");
    else
        printf("Student Not Found!\n");
}

/* DELETE STUDENT */
void deleteStudent() {
    struct student s;
    int roll, found = 0;
    FILE *fp = fopen(STUDENT_FILE, "r");
    FILE *temp = fopen("temp.txt", "w");

    printf("Enter Roll No to delete: ");
    scanf("%d", &roll);

    while (fscanf(fp, "%d %s %f", &s.roll, s.name, &s.marks) != EOF) {
        if (s.roll != roll)
            fprintf(temp, "%d %s %.2f\n", s.roll, s.name, s.marks);
        else
            found = 1;
    }

    fclose(fp);
    fclose(temp);

    remove(STUDENT_FILE);
    rename("temp.txt", STUDENT_FILE);

    if (found)
        printf("Student Deleted Successfully!\n");
    else
        printf("Student Not Found!\n");
}