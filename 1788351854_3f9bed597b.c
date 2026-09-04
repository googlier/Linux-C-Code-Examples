#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* Factory(void* arg) {
    int* size = (int*)arg;
    int* array = (int*)malloc(*size * sizeof(int));
    for (int i = 0; i < *size; i++) {
        array[i] = rand() % 100;
    }
    return array;
}

int main() {
    srand(time(0));
    int size = rand() % 10 + 1;
    int* array = (int*)Factory(&size);
    printf("Random array of size %d: ", size);
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
    free(array);
    return 0;
}