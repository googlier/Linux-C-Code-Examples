#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int value;
    int index;
} Element;

int compare(const void *a, const void *b) {
    return ((Element *)a)->value - ((Element *)b)->value;
}

int main() {
    srand(time(0));
    int arr[ARRAY_SIZE];
    Element elements[ARRAY_SIZE];

    // Fill array with random numbers
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 1000;
        elements[i].value = arr[i];
        elements[i].index = i;
    }

    // Sort elements based on their values
    qsort(elements, ARRAY_SIZE, sizeof(Element), compare);

    // Print sorted elements with their original indices
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("Value: %d, Original Index: %d\n", elements[i].value, elements[i].index);
    }

    return 0;
}