#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int arraySize = rand() % 10 + 5;
    int array[arraySize];

    for (int i = 0; i < arraySize; i++) {
        array[i] = rand() % 100;
    }

    int sum = 0;
    for (int i = 0; i < arraySize; i++) {
        sum += array[i];
    }

    printf("Sum of array elements: %d\n", sum);

    return 0;
}