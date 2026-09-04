#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern

#define MAX_NUMBERS 10

typedef struct {
    int numbers[MAX_NUMBERS];
    int count;
    int (*addNumber)(int);
    int (*removeNumber)(int);
    int (*getSum)(void);
} NumberStore;

NumberStore* getInstance() {
    static NumberStore instance;
    static int initialized = 0;

    if (!initialized) {
        instance.count = 0;
        instance.addNumber = NULL;
        instance.removeNumber = NULL;
        instance.getSum = NULL;
        initialized = 1;
    }

    return &instance;
}

int addNumber(int number) {
    NumberStore* instance = getInstance();
    if (instance->count < MAX_NUMBERS) {
        instance->numbers[instance->count++] = number;
        return 1;
    }
    return 0;
}

int removeNumber(int number) {
    NumberStore* instance = getInstance();
    for (int i = 0; i < instance->count; i++) {
        if (instance->numbers[i] == number) {
            for (int j = i; j < instance->count - 1; j++) {
                instance->numbers[j] = instance->numbers[j + 1];
            }
            instance->count--;
            return 1;
        }
    }
    return 0;
}

int getSum(void) {
    NumberStore* instance = getInstance();
    int sum = 0;
    for (int i = 0; i < instance->count; i++) {
        sum += instance->numbers[i];
    }
    return sum;
}

int main() {
    srand(time(NULL));

    NumberStore* store = getInstance();
    store->addNumber = addNumber;
    store->removeNumber = removeNumber;
    store->getSum = getSum;

    for (int i = 0; i < 20; i++) {
        int number = rand() % 100;
        if (store->addNumber(number)) {
            printf("Added %d, Sum: %d\n", number, store->getSum());
        } else {
            printf("Cannot add %d\n", number);
        }
    }

    for (int i = 0; i < 10; i++) {
        int number = rand() % 100;
        if (store->removeNumber(number)) {
            printf("Removed %d, Sum: %d\n", number, store->getSum());
        } else {
            printf("Cannot remove %d\n", number);
        }
    }

    return 0;
}