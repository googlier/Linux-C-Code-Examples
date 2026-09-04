#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int generateRandomNumber(int min, int max) {
    return min + rand() % (max - min + 1);
}

int main() {
    srand(time(NULL));
    int numbers[MAX];
    for (int i = 0; i < MAX; i++) {
        numbers[i] = generateRandomNumber(1, 1000);
    }
    qsort(numbers, MAX, sizeof(int), (int (*)(const void *, const void *))strcmp);
    for (int i = 0; i < MAX; i++) {
        printf("%d\n", numbers[i]);
    }
    return 0;
}