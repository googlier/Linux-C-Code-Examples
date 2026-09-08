#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE], i, j, max, index;

    for (i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 1000;
    }

    max = arr[0];
    index = 0;
    for (i = 1; i < ARRAY_SIZE; i++) {
        if (arr[i] > max) {
            max = arr[i];
            index = i;
        }
    }

    printf("Maximum number is %d at index %d\n", max, index);

    return 0;
}