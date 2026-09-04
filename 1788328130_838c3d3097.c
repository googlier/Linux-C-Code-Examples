#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_NUMBERS 10

typedef struct {
    int numbers[MAX_NUMBERS];
    int count;
} NumberGenerator;

NumberGenerator* getNumberGenerator() {
    static NumberGenerator *instance = NULL;
    if (instance == NULL) {
        instance = (NumberGenerator*)malloc(sizeof(NumberGenerator));
        instance->count = 0;
        srand(time(NULL));
    }
    return instance;
}

int generateRandomNumber() {
    NumberGenerator *generator = getNumberGenerator();
    if (generator->count < MAX_NUMBERS) {
        generator->numbers[generator->count++] = rand() % 100;
    }
    return generator->numbers[rand() % generator->count];
}

// Problem: Generate a list of 10 random numbers between 0 and 99
int main() {
    for (int i = 0; i < 10; i++) {
        printf("%d ", generateRandomNumber());
    }
    return 0;
}