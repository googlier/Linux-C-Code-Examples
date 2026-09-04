#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int value;
} Element;

typedef struct {
    Element **elements;
    int size;
    int capacity;
} Array;

void initArray(Array *array, int capacity) {
    array->elements = (Element **)malloc(capacity * sizeof(Element *));
    array->size = 0;
    array->capacity = capacity;
}

void addElement(Array *array, Element *element) {
    if (array->size == array->capacity) {
        array->capacity *= 2;
        array->elements = (Element **)realloc(array->elements, array->capacity * sizeof(Element *));
    }
    array->elements[array->size++] = element;
}

void swap(Element **a, Element **b) {
    Element *temp = *a;
    *a = *b;
    *b = temp;
}

int partition(Array *array, int low, int high) {
    int pivot = array->elements[high]->value;
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (array->elements[j]->value < pivot) {
            i++;
            swap(&array->elements[i], &array->elements[j]);
        }
    }
    swap(&array->elements[i + 1], &array->elements[high]);
    return (i + 1);
}

void quickSort(Array *array, int low, int high) {
    if (low < high) {
        int pi = partition(array, low, high);
        quickSort(array, low, pi - 1);
        quickSort(array, pi + 1, high);
    }
}

void displayArray(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->elements[i]->value);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Array array;
    initArray(&array, 10);

    for (int i = 0; i < 10; i++) {
        Element *element = (Element *)malloc(sizeof(Element));
        element->value = rand() % 100;
        addElement(&array, element);
    }

    printf("Original array: ");
    displayArray(&array);

    quickSort(&array, 0, array.size - 1);

    printf("Sorted array: ");
    displayArray(&array);

    for (int i = 0; i < array.size; i++) {
        free(array.elements[i]);
    }
    free(array.elements);

    return 0;
}