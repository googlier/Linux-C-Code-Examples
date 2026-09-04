#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int* shuffle(int* array, int size) {
    srand(time(NULL));
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
    return array;
}

int main() {
    int array[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int size = sizeof(array) / sizeof(array[0]);

    int* shuffledArray = shuffle(array, size);

    for (int i = 0; i < size; i++) {
        printf("%d ", shuffledArray[i]);
    }

    return 0;
}