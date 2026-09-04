#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_NUMBERS 100

// Singleton Class
typedef struct {
    int numbers[MAX_NUMBERS];
    int count;
    int* (*generateNumbers)();
} NumberGenerator;

// Singleton Method
NumberGenerator* NumberGeneratorGetInstance() {
    static NumberGenerator instance = {0};
    if (instance.count == 0) {
        instance.generateNumbers = NumberGeneratorGenerateNumbers;
        instance.count = 1;
    }
    return &instance;
}

// Singleton Method
int* NumberGeneratorGenerateNumbers() {
    static int numbers[MAX_NUMBERS];
    srand(time(NULL));
    for (int i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % 1000;
    }
    return numbers;
}

// Main Function
int main() {
    NumberGenerator* generator = NumberGeneratorGetInstance();
    int* numbers = generator->generateNumbers();

    printf("Generated Numbers:\n");
    for (int i = 0; i < MAX_NUMBERS; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    return 0;
}