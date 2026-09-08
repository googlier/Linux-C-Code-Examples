#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_ITERATIONS 1000

int* getRandomNumbers(int count) {
    static int* numbers;
    if (!numbers) {
        numbers = (int*)malloc(count * sizeof(int));
        srand(time(NULL));
        for (int i = 0; i < count; i++) {
            numbers[i] = rand() % 100;
        }
    }
    return numbers;
}

int main() {
    int count = 10;
    int* numbers = getRandomNumbers(count);
    for (int i = 0; i < count; i++) {
        printf("%d ", numbers[i]);
    }
    free(numbers);
    return 0;
}