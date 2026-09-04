#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void setData(Singleton* instance, int value) {
    instance->data = value;
}

int getData(Singleton* instance) {
    return instance->data;
}

// Problem: Generate a random number and store it in a singleton instance.
int main() {
    srand(time(0));
    int randomNumber = rand() % 100;

    Singleton* singletonInstance = getInstance();
    setData(singletonInstance, randomNumber);

    printf("Random Number: %d\n", getData(singletonInstance));

    return 0;
}