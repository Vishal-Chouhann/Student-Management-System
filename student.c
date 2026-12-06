 
#include <stdio.h>
#include <string.h>
#include "student.h"

#define FILE_NAME "students.dat"

 
void addStudent() {
    struct Student student, temp;
    FILE *fp;

    fp = fopen(FILE_NAME, "ab+");

    if (fp == NULL) {
        printf("Unable to open file!\n");
        return;
    }

    printf("Enter Student ID: ");
    scanf("%d", &student.id);

    // Check whether ID already exists
    rewind(fp);

    while (fread(&temp, sizeof(struct Student), 1, fp) == 1) {
        if (temp.id == student.id) {
            printf("Student ID already exists!\n");
            fclose(fp);
            return;
        }
    }

    printf("Enter Name: ");
    scanf(" %49[^\n]", student.name);

    printf("Enter Department: ");
    scanf(" %29[^\n]", student.department);

    printf("Enter Marks: ");
    scanf("%f", &student.marks);

    // Validate marks
    if (student.marks < 0 || student.marks > 100) {
        printf("Invalid marks! Enter marks between 0 and 100.\n");
        fclose(fp);
        return;
    }

    fseek(fp, 0, SEEK_END);

    fwrite(&student, sizeof(struct Student), 1, fp);

    fclose(fp);

    printf("Student added successfully!\n");
}


void viewStudents() {
    struct Student student;
    FILE *fp;

    fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        printf("No student records found!\n");
        return;
    }

    printf("\n--- Student Records ---\n");

    while (fread(&student, sizeof(struct Student), 1, fp) == 1) {
        printf("\nID: %d\n", student.id);
        printf("Name: %s\n", student.name);
        printf("Department: %s\n", student.department);
        printf("Marks: %.2f\n", student.marks);

        calculateGrade(student.marks);
    }

    fclose(fp);
}

void searchStudent() {
    struct Student student;
    FILE *fp;
    int id, found = 0;

    fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        printf("No student records found!\n");
        return;
    }

    printf("Enter Student ID to search: ");
    scanf("%d", &id);

    while (fread(&student, sizeof(struct Student), 1, fp) == 1) {
        if (student.id == id) {
            printf("\nStudent Found!\n");
            printf("ID: %d\n", student.id);
            printf("Name: %s\n", student.name);
            printf("Department: %s\n", student.department);
            printf("Marks: %.2f\n", student.marks);

            calculateGrade(student.marks);
            found = 1;
            break;
        }
    }

    if (found == 0) {
        printf("Student not found!\n");
    }

    fclose(fp);
}

void updateStudent() {
    struct Student student;
    FILE *fp, *temp;
    int id, found = 0;

    fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        printf("No student records found!\n");
        return;
    }

    temp = fopen("temp.dat", "wb");

    if (temp == NULL) {
        printf("Unable to create temporary file!\n");
        fclose(fp);
        return;
    }

    printf("Enter Student ID to update: ");
    scanf("%d", &id);

    while (fread(&student, sizeof(struct Student), 1, fp) == 1) {
        if (student.id == id) {
            printf("Enter New Name: ");
            scanf(" %49[^\n]", student.name);

            printf("Enter New Department: ");
            scanf(" %29[^\n]", student.department);

             printf("Enter New Marks: ");
scanf("%f", &student.marks);

if (student.marks < 0 || student.marks > 100) {
    printf("Invalid marks! Update cancelled.\n");
    fclose(fp);
    fclose(temp);
    remove("temp.dat");
    return;
} 
            found = 1;
        }

        fwrite(&student, sizeof(struct Student), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove(FILE_NAME);
    rename("temp.dat", FILE_NAME);

    if (found) {
        printf("Student updated successfully!\n");
    } else {
        printf("Student not found!\n");
    }
}

void deleteStudent() {
    struct Student student;
    FILE *fp, *temp;
    int id, found = 0;

    fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        printf("No student records found!\n");
        return;
    }

    temp = fopen("temp.dat", "wb");

    if (temp == NULL) {
        printf("Unable to create temporary file!\n");
        fclose(fp);
        return;
    }

    printf("Enter Student ID to delete: ");
    scanf("%d", &id);

    while (fread(&student, sizeof(struct Student), 1, fp) == 1) {
        if (student.id == id) {
            found = 1;
        } else {
            fwrite(&student, sizeof(struct Student), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove(FILE_NAME);
    rename("temp.dat", FILE_NAME);

    if (found) {
        printf("Student deleted successfully!\n");
    } else {
        printf("Student not found!\n");
    }
}

void calculateGrade(float marks) {
    if (marks >= 90) {
        printf("Grade: A\n");
    } else if (marks >= 80) {
        printf("Grade: B\n");
    } else if (marks >= 70) {
        printf("Grade: C\n");
    } else if (marks >= 60) {
        printf("Grade: D\n");
    } else {
        printf("Grade: F\n");
    }
}
