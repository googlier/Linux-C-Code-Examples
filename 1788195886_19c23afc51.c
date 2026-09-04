#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

static Singleton* instances[MAX_INSTANCES] = {NULL};

Singleton* getInstance(int value) {
    if (instances[0] == NULL) {
        instances[0] = (Singleton*)malloc(sizeof(Singleton));
        instances[0]->data = value;
    }
    return instances[0];
}

void freeInstance() {
    if (instances[0] != NULL) {
        free(instances[0]);
        instances[0] = NULL;
    }
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    Singleton* instance = getInstance(randomValue);
    printf("Singleton Instance Data: %d\n", instance->data);
    freeInstance();
    return 0;
}