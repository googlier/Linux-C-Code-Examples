#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_NUMBERS 100

typedef struct {
    int numbers[MAX_NUMBERS];
    int count;
    int (*getRandomNumber)(struct NumberGenerator*);
} NumberGenerator;

NumberGenerator* NumberGenerator getInstance() {
    static NumberGenerator instance = {0};
    if (instance.count == 0) {
        for (int i = 0; i < MAX_NUMBERS; i++) {
            instance.numbers[i] = rand() % 1000;
        }
        instance.count = MAX_NUMBERS;
    }
    return &instance;
}

int getRandomNumber(struct NumberGenerator* ng) {
    int index = rand() % ng->count;
    return ng->numbers[index];
}

int main() {
    srand(time(0));
    NumberGenerator* ng = getInstance();
    int randomNum = getRandomNumber(ng);
    printf("Random Number: %d\n", randomNum);
    return 0;
}