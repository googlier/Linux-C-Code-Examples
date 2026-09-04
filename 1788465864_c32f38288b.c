#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100

typedef struct {
    char name[50];
    int age;
} Student;

typedef struct {
    Student students[MAX_STUDENTS];
    int count;
} School;

void addStudent(School *school, char *name, int age) {
    if (school->count < MAX_STUDENTS) {
        strcpy(school->students[school->count].name, name);
        school->students[school->count].age = age;
        school->count++;
    }
}

void displayStudents(School *school) {
    for (int i = 0; i < school->count; i++) {
        printf("Student %d: %s, Age %d\n", i + 1, school->students[i].name, school->students[i].age);
    }
}

int main() {
    School mySchool;
    mySchool.count = 0;

    addStudent(&mySchool, "Alice", 20);
    addStudent(&mySchool, "Bob", 22);
    addStudent(&mySchool, "Charlie", 21);

    displayStudents(&mySchool);

    return 0;
}