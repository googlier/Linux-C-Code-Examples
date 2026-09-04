#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static int instance_count = 0;
    if (instance_count < MAX_INSTANCES) {
        Singleton* instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
        instance_count++;
        return instance;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int data = rand() % 100;

    Singleton* instance1 = getInstance(data);
    Singleton* instance2 = getInstance(data);

    if (instance1 == instance2) {
        printf("Singleton Pattern: Both instances are the same\n");
        printf("Data: %d\n", instance1->data);
    } else {
        printf("Singleton Pattern: Instances are different\n");
    }

    free(instance1);
    free(instance2);

    return 0;
}