#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Problem: Implement a function to generate a random number between a given range and return the sum of all even numbers in that range.

int sumEvenNumbersInRange(int start, int end) {
    int sum = 0;
    for (int i = start; i <= end; i++) {
        if (i % 2 == 0) {
            sum += i;
        }
    }
    return sum;
}

int main() {
    srand(time(0)); // Seed for random number generation

    int start = rand() % 100 + 1;
    int end = rand() % 100 + start;

    printf("Random Range: %d to %d\n", start, end);
    printf("Sum of Even Numbers: %d\n", sumEvenNumbersInRange(start, end));

    Singleton* instance = getInstance();
    instance->data = 42; // Example usage of Singleton

    return 0;
}