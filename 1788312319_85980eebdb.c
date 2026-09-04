#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void shuffle(int *array, size_t n) {
    if (n > 1) {
        size_t i;
        for (i = 0; i < n - 1; i++) {
            size_t j = i + rand() / (RAND_MAX / (n - i) + 1);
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
    srand(time(NULL));
    const size_t size = 10;
    int array[size] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    shuffle(array, size);
    print_array(array, size);
    return 0;
}