#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int size = rand() % 10 + 1;
    int array[size];

    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }

    printf("Original array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    int max_index = 0;
    for (int i = 1; i < size; i++) {
        if (array[i] > array[max_index]) {
            max_index = i;
        }
    }

    int temp = array[0];
    array[0] = array[max_index];
    array[max_index] = temp;

    printf("Array after swapping the first element with the maximum element: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}