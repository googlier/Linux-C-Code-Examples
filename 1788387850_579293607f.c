#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int id;
    char name[20];
} Employee;

void swap(Employee* a, Employee* b) {
    Employee temp = *a;
    *a = *b;
    *b = temp;
}

void quick_sort(Employee arr[], int low, int high) {
    if (low < high) {
        int pivot = arr[high].id;
        int i = low - 1;

        for (int j = low; j <= high - 1; j++) {
            if (arr[j].id < pivot) {
                i++;
                swap(&arr[i], &arr[j]);
            }
        }
        swap(&arr[i + 1], &arr[high]);
        int pi = i + 1;

        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

int main() {
    srand(time(NULL));
    int n = 10;
    Employee employees[10];

    for (int i = 0; i < n; i++) {
        employees[i].id = rand() % 100;
        sprintf(employees[i].name, "Employee%d", i);
    }

    quick_sort(employees, 0, n - 1);

    for (int i = 0; i < n; i++) {
        printf("ID: %d, Name: %s\n", employees[i].id, employees[i].name);
    }

    return 0;
}