#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void shuffle(int *array, size_t n) {
    if (n > 1) {
        size_t i;
        for (i = n - 1; i > 0; i--) {
            size_t j = (size_t)rand() / (RAND_MAX / (i + 1));
            int t = array[j];
            array[j] = array[i];
            array[i] = t;
        }
    }
}

int main() {
    srand(time(NULL));
    int numbers[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    size_t n = sizeof(numbers) / sizeof(numbers[0]);
    shuffle(numbers, n);
    for (size_t i = 0; i < n; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");
    return 0;
}