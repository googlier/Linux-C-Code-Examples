#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.size = ARRAY_SIZE;
    for(int i = 0; i < instance.size; i++) {
        instance.data[i] = rand() % 100;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*generateNumber)();
} NumberGenerator;

NumberGenerator* getRandomNumberGenerator() {
    static NumberGenerator generator;
    generator.generateNumber = rand;
    return &generator;
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    NumberGenerator* generator = getRandomNumberGenerator();

    int randomIndex = (*generator).generateNumber() % ARRAY_SIZE;
    printf("Random element from singleton array: %d\n", singleton->data[randomIndex]);

    return 0;
}