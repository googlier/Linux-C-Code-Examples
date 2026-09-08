#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1
static int instance_count = 0;

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    if (instance_count < MAX_INSTANCE) {
        instance_count++;
        Singleton* instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        return instance;
    } else {
        return NULL;
    }
}

void freeInstance(Singleton* instance) {
    free(instance);
}

int main() {
    srand(time(NULL));

    Singleton* instance1 = getInstance();
    if (instance1 != NULL) {
        printf("Instance 1 Data: %d\n", instance1->data);
        freeInstance(instance1);
    }

    Singleton* instance2 = getInstance();
    if (instance2 != NULL) {
        printf("Instance 2 Data: %d\n", instance2->data);
        freeInstance(instance2);
    }

    return 0;
}