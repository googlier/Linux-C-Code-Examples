#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    struct Singleton* instance;
};

struct Singleton* getInstance(int value) {
    static struct Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

void displaySingletonValue() {
    struct Singleton* singleton = getInstance(42);
    printf("Singleton Value: %d\n", singleton->value);
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    getInstance(randomValue);
    displaySingletonValue();
    return 0;
}