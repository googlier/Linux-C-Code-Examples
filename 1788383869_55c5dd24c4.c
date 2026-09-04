#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Observer pattern implementation
typedef struct Observer {
    int value;
    struct Observer *next;
} Observer;

typedef struct Subject {
    Observer *observers;
} Subject;

void subject_attach(Subject *s, Observer *o) {
    o->next = s->observers;
    s->observers = o;
}

void subject_notify(Subject *s, int value) {
    Observer *o = s->observers;
    while (o != NULL) {
        o->value = value;
        o = o->next;
    }
}

// Problem: Generate a random array of integers, sort it using bubble sort, and notify observers about the changes

int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

void bubble_sort(int arr[], int n) {
    int i, j;
    for (i = 0; i < n-1; i++) {
        for (j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
        subject_notify(&subject, arr[0]);
    }
}

int main() {
    srand(time(NULL));
    int array[ARRAY_SIZE];
    Subject subject = {NULL};

    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    printf("Original array: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    bubble_sort(array, ARRAY_SIZE);

    printf("Sorted array: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}