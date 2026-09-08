#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_NUMBERS 100

typedef struct {
    int numbers[MAX_NUMBERS];
    int count;
} NumberManager;

NumberManager *getNumberManager() {
    static NumberManager *instance = NULL;
    if (instance == NULL) {
        instance = (NumberManager *)malloc(sizeof(NumberManager));
        instance->count = 0;
        srand(time(NULL));
        for (int i = 0; i < MAX_NUMBERS; i++) {
            instance->numbers[i] = rand() % 1000;
        }
    }
    return instance;
}

int getRandomNumber() {
    NumberManager *manager = getNumberManager();
    if (manager->count == 0) {
        return -1; // No more numbers left
    }
    int index = rand() % manager->count;
    int number = manager->numbers[index];
    for (int i = index; i < manager->count - 1; i++) {
        manager->numbers[i] = manager->numbers[i + 1];
    }
    manager->count--;
    return number;
}

int main() {
    for (int i = 0; i < 15; i++) {
        printf("Random number: %d\n", getRandomNumber());
    }
    return 0;
}