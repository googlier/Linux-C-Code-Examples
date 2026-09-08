#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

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

int main() {
    srand(time(NULL));
    int array[MAX];
    for (int i = 0; i < MAX; i++) {
        array[i] = i + 1;
    }

    shuffle(array, MAX);

    for (int i = 0; i < MAX; i++) {
        printf("%d ", array[i]);
    }

    printf("\n");

    return 0;
}