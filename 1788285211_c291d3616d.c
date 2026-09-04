#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VALUE 100
#define ARRAY_SIZE 20

typedef struct {
    int data[ARRAY_SIZE];
    int length;
} Array;

Array create_array() {
    Array arr;
    arr.length = 0;
    return arr;
}

void add_element(Array *arr, int element) {
    if (arr->length < ARRAY_SIZE) {
        arr->data[arr->length++] = element;
    }
}

int find_max(Array arr) {
    int max = arr.data[0];
    for (int i = 1; i < arr.length; i++) {
        if (arr.data[i] > max) {
            max = arr.data[i];
        }
    }
    return max;
}

void shuffle_array(Array *arr) {
    srand(time(NULL));
    for (int i = arr->length - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->data[i];
        arr->data[i] = arr->data[j];
        arr->data[j] = temp;
    }
}

int main() {
    Array arr = create_array();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        add_element(&arr, rand() % MAX_VALUE);
    }

    printf("Original array: ");
    for (int i = 0; i < arr.length; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");

    shuffle_array(&arr);
    printf("Shuffled array: ");
    for (int i = 0; i < arr.length; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");

    int max = find_max(arr);
    printf("Maximum value in array: %d\n", max);

    return 0;
}