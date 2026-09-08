#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int arraySize = rand() % 10 + 5;
    int array[arraySize];
    
    for (int i = 0; i < arraySize; i++) {
        array[i] = rand() % 100;
    }

    int maxElement = array[0];
    for (int i = 1; i < arraySize; i++) {
        if (array[i] > maxElement) {
            maxElement = array[i];
        }
    }

    printf("Max element: %d\n", maxElement);

    return 0;
}