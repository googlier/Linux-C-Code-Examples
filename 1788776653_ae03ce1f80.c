#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int size = rand() % 10 + 1;
    int *array = (int *)malloc(size * sizeof(int));

    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }

    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }

    free(array);
    return 0;
}