#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*read)(struct Singleton*);
    void (*write)(struct Singleton*, int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = 0;
        instance.read = &readData;
        instance.write = &writeData;
        initialized = 1;
    }
    return &instance;
}

int readData(Singleton* instance) {
    return instance->data;
}

void writeData(Singleton* instance, int value) {
    instance->data = value;
}

// Problem: Generate a random number between 1 and 100 and store it in a Singleton instance using the Singleton Design Pattern.

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100 + 1;
    Singleton* singleton = getInstance();
    singleton->write(singleton, randomNumber);
    printf("Random number: %d\n", singleton->read(singleton));
    return 0;
}