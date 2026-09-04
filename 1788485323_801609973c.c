#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int value;
};

struct Singleton* getSingletonInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance != NULL) {
            instance->value = rand() % 100; // Random value between 0 and 99
        }
    }
    return instance;
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    struct Singleton* singleton = getSingletonInstance();
    printf("Singleton value: %d\n", singleton->value);
    return 0;
}