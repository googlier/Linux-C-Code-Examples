#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STUDENTS 100

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

void swap(Student *xp, Student *yp) {
    Student temp = *xp;
    *xp = *yp;
    *yp = temp;
}

int partition(Student arr[], int low, int high) {
    float pivot = arr[high].gpa;
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (arr[j].gpa < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void quickSort(Student arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void printStudents(Student arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("ID: %d, Name: %s, Age: %d, GPA: %.2f\n", arr[i].id, arr[i].name, arr[i].age, arr[i].gpa);
    }
}

int main() {
    srand(time(0));
    Student students[MAX_STUDENTS];
    int num_students = 0;

    for (int i = 0; i < MAX_STUDENTS; i++) {
        students[i].id = rand() % 1000;
        snprintf(students[i].name, sizeof(students[i].name), "Student%d", i);
        students[i].age = rand() % 20 + 18;
        students[i].gpa = (float)(rand() % 100) / 10.0;
        num_students++;
    }

    quickSort(students, 0, num_students - 1);

    printf("Sorted Students by GPA:\n");
    printStudents(students, num_students);

    return 0;
}