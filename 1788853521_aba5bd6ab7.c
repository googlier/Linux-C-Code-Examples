#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STUDENTS 100

typedef struct {
    char name[50];
    int age;
    float gpa;
} Student;

typedef struct {
    Student students[MAX_STUDENTS];
    int count;
} StudentList;

void addStudent(StudentList *list, Student student) {
    if (list->count < MAX_STUDENTS) {
        list->students[list->count] = student;
        list->count++;
    } else {
        printf("Student list is full\n");
    }
}

void printStudents(StudentList *list) {
    for (int i = 0; i < list->count; i++) {
        printf("Name: %s, Age: %d, GPA: %.2f\n", list->students[i].name, list->students[i].age, list->students[i].gpa);
    }
}

StudentList* filterStudentsByGPA(StudentList *list, float gpa) {
    StudentList *filtered = (StudentList*)malloc(sizeof(StudentList));
    filtered->count = 0;
    for (int i = 0; i < list->count; i++) {
        if (list->students[i].gpa >= gpa) {
            addStudent(filtered, list->students[i]);
        }
    }
    return filtered;
}

int main() {
    srand(time(NULL));

    StudentList students;
    students.count = 0;

    for (int i = 0; i < 10; i++) {
        Student student;
        strcpy(student.name, "Student");
        student.age = rand() % 21 + 18; // 18-40
        student.gpa = (float)(rand() % 100) / 20; // 0-5.0
        addStudent(&students, student);
    }

    printf("All Students:\n");
    printStudents(&students);

    float gpaThreshold = 3.0;
    StudentList *filteredStudents = filterStudentsByGPA(&students, gpaThreshold);

    printf("\nStudents with GPA >= %.2f:\n", gpaThreshold);
    printStudents(filteredStudents);

    free(filteredStudents);

    return 0;
}