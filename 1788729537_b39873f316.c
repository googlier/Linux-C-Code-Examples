#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

void setData(Singleton* instance, int value) {
    instance->data = value;
}

int getData(Singleton* instance) {
    return instance->data;
}

// Problem: Generate a random number between 1 and 100 and store it in the singleton instance
int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    int randomValue = rand() % 100 + 1;
    setData(instance, randomValue);
    printf("Random Value: %d\n", getData(instance));
    return 0;
}