#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
} Element;

void swap(Element *a, Element *b) {
    Element temp = *a;
    *a = *b;
    *b = temp;
}

void shuffle(Element *array, size_t n) {
    srand(time(NULL));
    for (size_t i = n - 1; i > 0; --i) {
        size_t j = rand() % (i + 1);
        swap(&array[i], &array[j]);
    }
}

void printArray(Element *array, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        printf("%d ", array[i].value);
    }
    printf("\n");
}

int main() {
    Element array[ARRAY_SIZE];
    for (size_t i = 0; i < ARRAY_SIZE; ++i) {
        array[i].value = i + 1;
    }

    printf("Original array: ");
    printArray(array, ARRAY_SIZE);

    shuffle(array, ARRAY_SIZE);

    printf("Shuffled array: ");
    printArray(array, ARRAY_SIZE);

    return 0;
}