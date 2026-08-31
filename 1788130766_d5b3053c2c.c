```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int value;
    int frequency;
} Element;

void generateRandomArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void countFrequency(Element elements[], int arr[], int size) {
    for (int i = 0; i < size; i++) {
        elements[i].value = arr[i];
        elements[i].frequency = 0;
        for (int j = 0; j < size; j++) {
            if (arr[j] == arr[i]) {
                elements[i].frequency++;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];
    Element elements[ARRAY_SIZE];

    generateRandomArray(arr, ARRAY_SIZE);
    countFrequency(elements, arr, ARRAY_SIZE);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        if (elements[i].frequency > 0) {
            printf("Value: %d, Frequency: %d\n", elements[i].value, elements[i].frequency);
        }
    }

    return 0;
}
```