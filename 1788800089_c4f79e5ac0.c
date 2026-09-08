#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int array[100];
    int size = 100;

    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }

    printf("Original array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Applying Singleton Design Pattern
    static int instance = 0;
    if (instance == 0) {
        for (int i = 0; i < size; i++) {
            array[i] = array[i] * 2;
        }
        instance = 1;
    }

    printf("Modified array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}