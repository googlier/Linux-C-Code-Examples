#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

void* Factory(void* param) {
    int* array = (int*)malloc(SIZE * sizeof(int));
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
    }
    return array;
}

int main() {
    void* result = Factory(NULL);
    int* array = (int*)result;
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    free(array);
    return 0;
}