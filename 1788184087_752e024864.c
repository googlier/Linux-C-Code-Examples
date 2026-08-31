#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Array;

Array* create_array() {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->count = 0;
    return arr;
}

void insert_array(Array* arr, int value) {
    if (arr->count < ARRAY_SIZE) {
        arr->data[arr->count++] = value;
    }
}

void shuffle_array(Array* arr) {
    for (int i = arr->count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->data[i];
        arr->data[i] = arr->data[j];
        arr->data[j] = temp;
    }
}

int find_max(Array* arr) {
    if (arr->count == 0) {
        return -1;
    }
    int max = arr->data[0];
    for (int i = 1; i < arr->count; i++) {
        if (arr->data[i] > max) {
            max = arr->data[i];
        }
    }
    return max;
}

int main() {
    srand(time(NULL));
    Array* arr = create_array();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        insert_array(arr, rand() % 100);
    }
    shuffle_array(arr);
    int max = find_max(arr);
    printf("Max value: %d\n", max);
    free(arr);
    return 0;
}