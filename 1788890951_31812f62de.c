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
} StudentList;

void addStudent(StudentList *list, Student *student) {
    if (list->count < MAX_STUDENTS) {
        list->students[list->count++] = *student;
    } else {
        printf("Student list is full\n");
    }
}

void printStudents(StudentList *list) {
    for (int i = 0; i < list->count; i++) {
        printf("Name: %s, Age: %d\n", list->students[i].name, list->students[i].age);
    }
}

int main() {
    StudentList studentList = {0};
    Student student1 = {"Alice", 20};
    Student student2 = {"Bob", 22};

    addStudent(&studentList, &student1);
    addStudent(&studentList, &student2);

    printStudents(&studentList);

    return 0;
}