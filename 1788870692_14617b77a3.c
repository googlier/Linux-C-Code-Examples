#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int size = rand() % 10 + 1;

    int* array = (int*)malloc(size * sizeof(int));
    if (array == NULL) {
        return 1;
    }

    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }

    int max = array[0];
    for (int i = 1; i < size; i++) {
        if (array[i] > max) {
            max = array[i];
        }
    }

    printf("Max element: %d\n", max);

    free(array);
    return 0;
}