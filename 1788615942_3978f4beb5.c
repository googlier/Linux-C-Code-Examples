#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct {
    int data[MAX];
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.size == 0) {
        srand(time(0));
        for (int i = 0; i < MAX; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.size = MAX;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*generateNumber)();
} NumberGenerator;

int randomGenerator() {
    return rand() % 100;
}

NumberGenerator* getNumberGenerator() {
    static NumberGenerator generator = {randomGenerator};
    return &generator;
}

int main() {
    NumberGenerator* generator = getNumberGenerator();
    Singleton* singleton = getInstance();

    int randomNum = generator->generateNumber();
    int index = randomNum % MAX;

    printf("Random Number: %d\n", randomNum);
    printf("Value at random index: %d\n", singleton->data[index]);

    return 0;
}