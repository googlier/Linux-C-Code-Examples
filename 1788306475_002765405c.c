#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
#define INSTANCE_ID 0

typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instances[MAX_INSTANCES] = {NULL};
    int id = INSTANCE_ID;
    if (instances[id] == NULL) {
        instances[id] = (Singleton*)malloc(sizeof(Singleton));
        instances[id]->value = rand() % 100;
    }
    return instances[id];
}

void freeInstance() {
    int id = INSTANCE_ID;
    if (instances[id] != NULL) {
        free(instances[id]);
        instances[id] = NULL;
    }
}

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    printf("Random Value: %d\n", instance->value);
    freeInstance();
    return 0;
}