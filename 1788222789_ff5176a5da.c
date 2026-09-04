#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_NUMBERS 100

typedef struct {
    int numbers[MAX_NUMBERS];
    int count;
} RandomNumberGenerator;

RandomNumberGenerator* getInstance() {
    static RandomNumberGenerator instance;
    if (instance.count == 0) {
        srand(time(NULL));
        for (int i = 0; i < MAX_NUMBERS; i++) {
            instance.numbers[i] = rand() % 1000;
        }
        instance.count = MAX_NUMBERS;
    }
    return &instance;
}

int getRandomNumber() {
    RandomNumberGenerator* instance = getInstance();
    return instance->numbers[rand() % MAX_NUMBERS];
}

int main() {
    int random_number = getRandomNumber();
    printf("Random Number: %d\n", random_number);
    return 0;
}