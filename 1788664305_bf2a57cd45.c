#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* create_array(int size) {
    return malloc(size * sizeof(int));
}

void populate_array(void* array, int size) {
    int* arr = (int*)array;
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void print_array(void* array, int size) {
    int* arr = (int*)array;
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int sum_array(void* array, int size) {
    int* arr = (int*)array;
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum;
}

int main() {
    srand(time(NULL));
    void* array = create_array(SIZE);
    populate_array(array, SIZE);
    print_array(array, SIZE);
    printf("Sum: %d\n", sum_array(array, SIZE));
    free(array);
    return 0;
}