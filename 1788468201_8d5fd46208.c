#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*readData)();
    void (*writeData)(int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = 0;
        instance.readData = &readData;
        instance.writeData = &writeData;
        initialized = 1;
    }
    return &instance;
}

int readData() {
    Singleton* instance = getInstance();
    return instance->data;
}

void writeData(int value) {
    Singleton* instance = getInstance();
    instance->data = value;
}

// Problem: Implement a function to generate and print a random number between 1 and 100
// and then store it in a singleton instance.

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100 + 1;
    getInstance()->writeData(randomNumber);
    printf("Random number generated and stored in Singleton: %d\n", getInstance()->readData());
    return 0;
}