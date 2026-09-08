#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* create_array(int size) {
    return malloc(size * sizeof(int));
}

void initialize_array(void* arr, int size, int min, int max) {
    int* array = (int*)arr;
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        array[i] = min + rand() % (max - min + 1);
    }
}

void print_array(void* arr, int size) {
    int* array = (int*)arr;
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    void* myArray = create_array(SIZE);
    initialize_array(myArray, SIZE, 1, 100);
    print_array(myArray, SIZE);
    free(myArray);
    return 0;
}