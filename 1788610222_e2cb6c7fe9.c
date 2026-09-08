#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void shuffle(int *array, size_t n) {
    srand(time(0));
    for(size_t i = n - 1; i > 0; i--) {
        size_t j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

int main() {
    int array[SIZE] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    shuffle(array, SIZE);
    for(int i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    return 0;
}