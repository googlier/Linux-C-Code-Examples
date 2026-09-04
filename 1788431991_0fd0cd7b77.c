#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_NUMBERS 100

typedef struct {
    int *numbers;
    int count;
    int initialized;
} NumberGenerator;

NumberGenerator *getInstance() {
    static NumberGenerator instance;
    if (!instance.initialized) {
        instance.numbers = (int *)malloc(MAX_NUMBERS * sizeof(int));
        srand(time(NULL));
        for (int i = 0; i < MAX_NUMBERS; i++) {
            instance.numbers[i] = rand() % 1000;
        }
        instance.count = 0;
        instance.initialized = 1;
    }
    return &instance;
}

int getNextNumber() {
    NumberGenerator *generator = getInstance();
    if (generator->count >= MAX_NUMBERS) {
        return -1;
    }
    return generator->numbers[generator->count++];
}

// Problem: Generate a random number between 1 and 100 and print it without using any standard library functions for random numbers.

int main() {
    int random_number = getNextNumber();
    printf("Random number: %d\n", random_number);
    return 0;
}