#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int value;
} Singleton;

static Singleton *instance = NULL;
static int instance_count = 0;

Singleton* getInstance() {
    if (instance_count < MAX_INSTANCE) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->value = rand() % 100;
        }
        instance_count++;
    }
    return instance;
}

void destroyInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        instance_count = 0;
    }
}

int main() {
    srand(time(NULL));
    getInstance();
    printf("Singleton Value: %d\n", getInstance()->value);
    destroyInstance();
    return 0;
}