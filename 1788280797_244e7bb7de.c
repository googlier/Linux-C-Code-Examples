#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void shuffle(int *array, size_t n) {
    if (n > 1) {
        srand(time(NULL));
        for (size_t i = n - 1; i > 0; i--) {
            size_t j = (size_t)rand() / (RAND_MAX / (i + 1));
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
    int array[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    size_t n = sizeof(array) / sizeof(array[0]);

    shuffle(array, n);
    print_array(array, n);

    return 0;
}