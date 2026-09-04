#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

int main() {
    srand(time(0));
    int array[ARRAY_SIZE];
    int target = rand() % ARRAY_SIZE;

    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    for (int i = 0; i < ARRAY_SIZE; i++) {
        if (array[i] == target) {
            printf("Target found at index %d\n", i);
            return 0;
        }
    }

    printf("Target not found\n");
    return 0;
}