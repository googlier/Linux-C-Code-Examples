#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define INSTANCE_NAME SingletonInstance

typedef struct Singleton {
    int value;
} Singleton;

static Singleton* INSTANCE_NAME = NULL;

Singleton* getInstance() {
    if (INSTANCE_NAME == NULL) {
        INSTANCE_NAME = (Singleton*)malloc(sizeof(Singleton));
        INSTANCE_NAME->value = rand() % 100;
    }
    return INSTANCE_NAME;
}

void freeInstance() {
    if (INSTANCE_NAME != NULL) {
        free(INSTANCE_NAME);
        INSTANCE_NAME = NULL;
    }
}

int main() {
    srand(time(0));
    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);
    freeInstance();
    return 0;
}