#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

int main() {
    srand(time(NULL));
    int size = rand() % MAX_SIZE + 1;
    int array[MAX_SIZE];
    int i, j, temp, minIndex;

    for (i = 0; i < size; i++) {
        array[i] = rand() % 1000;
    }

    for (i = 0; i < size - 1; i++) {
        minIndex = i;
        for (j = i + 1; j < size; j++) {
            if (array[j] < array[minIndex]) {
                minIndex = j;
            }
        }
        temp = array[minIndex];
        array[minIndex] = array[i];
        array[i] = temp;
    }

    printf("Sorted Array: ");
    for (i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}