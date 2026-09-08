#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void shuffle(int *array, size_t n) {
    if (n > 1) {
        srand(time(NULL));
        size_t i;
        for (i = n - 1; i > 0; i--) {
            size_t j = (unsigned int)rand() % (i + 1);
            int t = array[j];
            array[j] = array[i];
            array[i] = t;
        }
    }
}

void print_array(int *array, size_t n) {
    for (size_t i = 0; i < n; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    int array[SIZE] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    shuffle(array, SIZE);
    print_array(array, SIZE);
    return 0;
}