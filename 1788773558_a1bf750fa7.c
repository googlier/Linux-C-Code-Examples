#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void* create_array(int size) {
    return malloc(size * sizeof(int));
}

void fill_array(void* array, int size) {
    int* int_array = (int*)array;
    for (int i = 0; i < size; i++) {
        int_array[i] = rand() % 100;
    }
}

void print_array(void* array, int size) {
    int* int_array = (int*)array;
    for (int i = 0; i < size; i++) {
        printf("%d ", int_array[i]);
    }
    printf("\n");
}

void destroy_array(void* array) {
    free(array);
}

int main() {
    srand(time(NULL));
    void* array = create_array(ARRAY_SIZE);
    fill_array(array, ARRAY_SIZE);
    print_array(array, ARRAY_SIZE);
    destroy_array(array);
    return 0;
}