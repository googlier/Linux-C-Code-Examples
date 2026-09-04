#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int size = rand() % 10 + 5;
    int *array = (int *)malloc(size * sizeof(int));
    int i;

    for (i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }

    for (i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    free(array);
    return 0;
}