#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 5

typedef struct {
    char name[50];
    int age;
    char major[50];
} Student;

Student students[MAX_STUDENTS];

void inputStudent(Student *student) {
    printf("Enter name: ");
    scanf("%s", student->name);
    printf("Enter age: ");
    scanf("%d", &student->age);
    printf("Enter major: ");
    scanf("%s", student->major);
}

void displayStudents() {
    printf("\nStudents List:\n");
    for (int i = 0; i < MAX_STUDENTS; i++) {
        if (strlen(students[i].name) != 0) {
            printf("Name: %s, Age: %d, Major: %s\n", students[i].name, students[i].age, students[i].major);
        }
    }
}

int main() {
    for (int i = 0; i < MAX_STUDENTS; i++) {
        inputStudent(&students[i]);
    }
    displayStudents();
    return 0;
}