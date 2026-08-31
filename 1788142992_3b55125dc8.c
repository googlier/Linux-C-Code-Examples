```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
} Array;

void initialize_array(Array *array) {
    srand(time(0));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array->data[i] = rand() % 100;
    }
}

void print_array(Array *array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void bubble_sort(Array *array) {
    int temp;
    for (int i = 0; i < ARRAY_SIZE - 1; i++) {
        for (int j = 0; j < ARRAY_SIZE - i - 1; j++) {
            if (array->data[j] > array->data[j + 1]) {
                temp = array->data[j];
                array->data[j] = array->data[j + 1];
                array->data[j + 1] = temp;
            }
        }
    }
}

int main() {
    Array my_array;
    initialize_array(&my_array);
    printf("Original Array: ");
    print_array(&my_array);
    bubble_sort(&my_array);
    printf("Sorted Array: ");
    print_array(&my_array);
    return 0;
}
```