#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
    int frequency;
} Element;

void swap(Element *a, Element *b) {
    Element temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(Element arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j].value > arr[j + 1].value) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        swap(&arr[i], &arr[minIndex]);
    }
}

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];
    Element elements[ARRAY_SIZE];

    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
        elements[i].value = arr[i];
        elements[i].frequency = 1;
    }

    for (int i = 0; i < ARRAY_SIZE; i++) {
        for (int j = i + 1; j < ARRAY_SIZE; j++) {
            if (elements[i].value == elements[j].value) {
                elements[j].frequency++;
                elements[i].frequency++;
                i++;
            }
        }
    }

    bubbleSort(elements, ARRAY_SIZE);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("Value: %d, Frequency: %d\n", elements[i].value, elements[i].frequency);
    }

    selectionSort(arr, ARRAY_SIZE);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("Sorted: %d\n", arr[i]);
    }

    return 0;
}