#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_NAME_LENGTH 50

typedef struct Student {
    char name[MAX_NAME_LENGTH];
    int age;
    int grade;
} Student;

typedef struct StudentDatabase {
    Student students[MAX_STUDENTS];
    int count;
} StudentDatabase;

void addStudent(StudentDatabase *db, Student student) {
    if (db->count < MAX_STUDENTS) {
        db->students[db->count] = student;
        db->count++;
    }
}

void displayStudents(StudentDatabase *db) {
    for (int i = 0; i < db->count; i++) {
        printf("Name: %s, Age: %d, Grade: %d\n", db->students[i].name, db->students[i].age, db->students[i].grade);
    }
}

int main() {
    StudentDatabase db = {0};
    Student student1 = {"John Doe", 18, 95};
    Student student2 = {"Jane Smith", 17, 88};

    addStudent(&db, student1);
    addStudent(&db, student2);

    displayStudents(&db);

    return 0;
}