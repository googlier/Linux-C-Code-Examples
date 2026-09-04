#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
    int priority;
} Task;

void swap(Task *a, Task *b) {
    Task temp = *a;
    *a = *b;
    *b = temp;
}

void heapify(Task arr[], int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left].priority > arr[largest].priority)
        largest = left;

    if (right < n && arr[right].priority > arr[largest].priority)
        largest = right;

    if (largest != i) {
        swap(&arr[i], &arr[largest]);
        heapify(arr, n, largest);
    }
}

void buildHeap(Task arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);
}

void heapSort(Task arr[], int n) {
    buildHeap(arr, n);

    for (int i = n - 1; i > 0; i--) {
        swap(&arr[0], &arr[i]);
        heapify(arr, i, 0);
    }
}

int main() {
    srand(time(NULL));
    Task tasks[SIZE];
    for (int i = 0; i < SIZE; i++) {
        tasks[i].value = rand() % 100;
        tasks[i].priority = rand() % 10;
    }

    heapSort(tasks, SIZE);

    for (int i = 0; i < SIZE; i++)
        printf("%d (Priority: %d)\n", tasks[i].value, tasks[i].priority);

    return 0;
}