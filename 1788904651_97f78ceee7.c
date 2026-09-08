#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

void* create_array(int size) {
    return malloc(size * sizeof(int));
}

void fill_array(void* arr, int size) {
    int* array = (int*)arr;
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
}

void print_array(void* arr, int size) {
    int* array = (int*)arr;
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

void* reverse_array(void* arr, int size) {
    int* array = (int*)arr;
    int* reversed = create_array(size);
    for (int i = 0; i < size; i++) {
        reversed[i] = array[size - i - 1];
    }
    return reversed;
}

int main() {
    srand(time(NULL));
    void* arr = create_array(SIZE);
    fill_array(arr, SIZE);
    print_array(arr, SIZE);
    void* reversed = reverse_array(arr, SIZE);
    print_array(reversed, SIZE);
    free(arr);
    free(reversed);
    return 0;
}