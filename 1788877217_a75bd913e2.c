#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Array;

void init_array(Array *arr) {
    arr->size = 0;
}

void add_element(Array *arr, int value) {
    if (arr->size < MAX_SIZE) {
        arr->data[arr->size++] = value;
    }
}

int search_element(Array *arr, int value) {
    for (int i = 0; i < arr->size; i++) {
        if (arr->data[i] == value) {
            return i;
        }
    }
    return -1;
}

int main() {
    srand(time(0));
    Array myArray;
    init_array(&myArray);

    for (int i = 0; i < 10; i++) {
        add_element(&myArray, rand() % 100);
    }

    int searchValue = rand() % 100;
    int result = search_element(&myArray, searchValue);

    if (result != -1) {
        printf("Element %d found at index %d\n", searchValue, result);
    } else {
        printf("Element %d not found\n", searchValue);
    }

    return 0;
}