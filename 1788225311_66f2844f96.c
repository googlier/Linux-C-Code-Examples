#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

static Singleton* instances[MAX_INSTANCES] = { NULL };
static int instance_count = 0;

Singleton* getInstance() {
    if (instance_count < MAX_INSTANCES) {
        if (instances[instance_count] == NULL) {
            instances[instance_count] = (Singleton*)malloc(sizeof(Singleton));
            instances[instance_count]->value = rand() % 100;
        }
        instance_count++;
    }
    return instances[0];
}

void freeInstances() {
    for (int i = 0; i < instance_count; i++) {
        free(instances[i]);
    }
    instance_count = 0;
}

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);
    freeInstances();
    return 0;
}