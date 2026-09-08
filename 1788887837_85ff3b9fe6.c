#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

void setData(Singleton* instance, int value) {
    instance->data = value;
}

int getData(Singleton* instance) {
    return instance->data;
}

// Problem: Generate a random number between 1 and 100 and store it in the Singleton instance's data

int main() {
    srand(time(0));
    int randomNumber = rand() % 100 + 1;

    Singleton* singleton = getInstance();
    setData(singleton, randomNumber);

    printf("Random Number: %d\n", getData(singleton));

    return 0;
}