#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->value = rand() % 100;
        }
        instanceCount++;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    Singleton* s = getInstance();
    printf("Singleton Value: %d\n", s->value);
    return 0;
}