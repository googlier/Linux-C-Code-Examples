#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_NUMBERS 100

typedef struct {
    int numbers[MAX_NUMBERS];
    int count;
} NumberPool;

NumberPool* getInstance() {
    static NumberPool instance;
    if (instance.count == 0) {
        srand(time(0));
        for (int i = 0; i < MAX_NUMBERS; i++) {
            instance.numbers[i] = rand() % 1000;
        }
        instance.count = MAX_NUMBERS;
    }
    return &instance;
}

int getRandomNumber() {
    NumberPool* pool = getInstance();
    return pool->numbers[rand() % pool->count];
}

int main() {
    printf("Random Number: %d\n", getRandomNumber());
    return 0;
}