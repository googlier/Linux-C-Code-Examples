#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int value;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100; // Random value between 0 and 99
    }
    return instance;
}

// Function to modify the singleton value
void modifySingleton(int newValue) {
    struct Singleton* singleton = getInstance();
    singleton->value = newValue;
}

// Function to get the singleton value
int getSingletonValue() {
    struct Singleton* singleton = getInstance();
    return singleton->value;
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    printf("Initial Singleton Value: %d\n", getSingletonValue());
    modifySingleton(42);
    printf("Modified Singleton Value: %d\n", getSingletonValue());

    return 0;
}