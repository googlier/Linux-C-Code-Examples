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
        if (instance == NULL) {
            return NULL;
        }
        instance->value = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    struct Singleton *singletonInstance = getSingletonInstance();
    if (singletonInstance != NULL) {
        printf("Singleton Instance Value: %d\n", singletonInstance->value);
    } else {
        printf("Failed to create Singleton Instance\n");
    }
    return 0;
}