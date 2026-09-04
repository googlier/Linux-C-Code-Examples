#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*addValue)(struct Singleton*, int);
    int (*getValue)(struct Singleton*);
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
        instance->addValue = (int (*)(struct Singleton*, int))addValue;
        instance->getValue = (int (*)(struct Singleton*))getValue;
    }
    return instance;
}

int addValue(Singleton* s, int val) {
    s->value += val;
    return s->value;
}

int getValue(Singleton* s) {
    return s->value;
}

// Problem: Implement a program that generates a random number between 1 and 100 and adds it to a singleton instance's value. Print the final value after adding 5 random numbers.

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();

    for (int i = 0; i < 5; i++) {
        int randomNumber = rand() % 100 + 1;
        int result = singleton->addValue(singleton, randomNumber);
        printf("Added %d, New Value: %d\n", randomNumber, result);
    }

    printf("Final Value: %d\n", singleton->getValue(singleton));

    free(singleton);
    return 0;
}