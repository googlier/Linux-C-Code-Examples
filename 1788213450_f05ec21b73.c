#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int array_size = 10;
    int* array = (int*)malloc(array_size * sizeof(int));
    for (int i = 0; i < array_size; i++) {
        array[i] = rand() % 100;
    }

    int* max_element = array;
    for (int i = 1; i < array_size; i++) {
        if (*max_element < array[i]) {
            max_element = &array[i];
        }
    }

    printf("Max element: %d\n", *max_element);

    free(array);
    return 0;
}