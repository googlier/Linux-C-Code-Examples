#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int size = rand() % 10 + 1;
    int array[size];
    int i, j, temp;

    for (i = 0; i < size; i++) {
        array[i] = rand() % 100 + 1;
    }

    for (i = 0; i < size - 1; i++) {
        for (j = i + 1; j < size; j++) {
            if (array[i] < array[j]) {
                temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }
    }

    printf("Descending order array: \n");
    for (i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }

    return 0;
}