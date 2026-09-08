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

    int max = array[0];
    for (i = 1; i < size; i++) {
        if (array[i] > max) {
            max = array[i];
        }
    }

    printf("The maximum number is: %d\n", max);
    free(array);
    return 0;
}