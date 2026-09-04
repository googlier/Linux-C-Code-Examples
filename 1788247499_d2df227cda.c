#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
#define INSTANCE_ID 0

typedef struct Singleton {
    int id;
    int value;
} Singleton;

Singleton* getInstance(int id) {
    static Singleton instances[MAX_INSTANCES] = {0};
    if (id < MAX_INSTANCES) {
        instances[id].id = id;
        instances[id].value = rand() % 100;
        return &instances[id];
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    Singleton* instance = getInstance(INSTANCE_ID);
    if (instance) {
        printf("Singleton Instance ID: %d\n", instance->id);
        printf("Random Value: %d\n", instance->value);
    } else {
        printf("Failed to get Singleton instance\n");
    }

    return 0;
}