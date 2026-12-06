 
#ifndef STUDENT_H
#define STUDENT_H

struct Student {
    int id;
    char name[50];
    char department[30];
    float marks;
};

void addStudent();
void viewStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
void calculateGrade(float marks);

#endif
