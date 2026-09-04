#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instanceCount++;
    }
    return instance;
}

int main() {
    srand(time(0));
    Singleton* instance = getInstance();
    printf("Random value from Singleton: %d\n", instance->value);
    return 0;
}