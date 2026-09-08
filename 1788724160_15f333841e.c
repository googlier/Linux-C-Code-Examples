#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    int data[MAX_LEN];
    int size;
} Array;

void init_array(Array *arr) {
    arr->size = 0;
}

void add_element(Array *arr, int elem) {
    if (arr->size < MAX_LEN) {
        arr->data[arr->size++] = elem;
    }
}

int search_element(Array *arr, int elem) {
    for (int i = 0; i < arr->size; i++) {
        if (arr->data[i] == elem) {
            return i;
        }
    }
    return -1;
}

int main() {
    Array my_array;
    init_array(&my_array);

    add_element(&my_array, 10);
    add_element(&my_array, 20);
    add_element(&my_array, 30);

    int index = search_element(&my_array, 20);
    if (index != -1) {
        printf("Element found at index: %d\n", index);
    } else {
        printf("Element not found\n");
    }

    return 0;
}