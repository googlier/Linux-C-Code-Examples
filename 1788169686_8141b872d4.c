#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE(x) ((x*)instance())

typedef struct Singleton {
    int data;
    struct Singleton *instance;
    Singleton(int d) : data(d), instance(NULL) {}
    static Singleton *instance() {
        static Singleton *inst = NULL;
        if (inst == NULL) {
            inst = new Singleton(0);
        }
        return inst;
    }
} Singleton;

// Problem: Implement a function to generate and return a random number between 1 and 100
int generateRandomNumber() {
    srand(time(NULL));
    return rand() % 100 + 1;
}

int main() {
    int randomNumber = generateRandomNumber();
    printf("Random Number: %d\n", randomNumber);
    Singleton *singleton = INSTANCE(Singleton);
    singleton->data = randomNumber;
    printf("Singleton Data: %d\n", singleton->data);
    return 0;
}