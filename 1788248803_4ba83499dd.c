#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TASKS 10

typedef struct {
    int id;
    char description[100];
    int priority;
} Task;

void swap(Task* a, Task* b) {
    Task temp = *a;
    *a = *b;
    *b = temp;
}

int partition(Task arr[], int low, int high) {
    Task pivot = arr[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (arr[j].priority > pivot.priority) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void quickSort(Task arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int main() {
    srand(time(0));
    Task tasks[MAX_TASKS];
    for (int i = 0; i < MAX_TASKS; i++) {
        tasks[i].id = i + 1;
        snprintf(tasks[i].description, sizeof(tasks[i].description), "Task %d", i + 1);
        tasks[i].priority = rand() % 100;
    }

    printf("Unsorted tasks:\n");
    for (int i = 0; i < MAX_TASKS; i++) {
        printf("ID: %d, Description: %s, Priority: %d\n", tasks[i].id, tasks[i].description, tasks[i].priority);
    }

    quickSort(tasks, 0, MAX_TASKS - 1);

    printf("\nSorted tasks by priority (descending):\n");
    for (int i = 0; i < MAX_TASKS; i++) {
        printf("ID: %d, Description: %s, Priority: %d\n", tasks[i].id, tasks[i].description, tasks[i].priority);
    }

    return 0;
}