#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} Student;

typedef struct {
    Student students[MAX_STUDENTS];
    int count;
} School;

void add_student(School *school, const char *name, int age) {
    if (school->count < MAX_STUDENTS) {
        strcpy(school->students[school->count].name, name);
        school->students[school->count].age = age;
        school->count++;
    }
}

void print_students(const School *school) {
    for (int i = 0; i < school->count; i++) {
        printf("Student %d: %s, %d\n", i + 1, school->students[i].name, school->students[i].age);
    }
}

int main() {
    School school = {0};

    add_student(&school, "Alice", 20);
    add_student(&school, "Bob", 22);
    add_student(&school, "Charlie", 21);

    print_students(&school);

    return 0;
}