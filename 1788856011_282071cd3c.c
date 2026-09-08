#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STUDENTS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int grade;
} Student;

void swap(Student *a, Student *b) {
    Student temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(Student arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j].grade < arr[j+1].grade) {
                swap(&arr[j], &arr[j+1]);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int n = rand() % MAX_STUDENTS + 1;

    Student students[MAX_STUDENTS];
    for (int i = 0; i < n; i++) {
        snprintf(students[i].name, MAX_NAME_LENGTH, "Student%d", i+1);
        students[i].grade = rand() % 100 + 1;
    }

    bubbleSort(students, n);

    printf("Sorted Students by Grade:\n");
    for (int i = 0; i < n; i++) {
        printf("Name: %s, Grade: %d\n", students[i].name, students[i].grade);
    }

    return 0;
}