#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    int instance_count;
    struct Singleton *instance;
} Singleton;

Singleton* getSingletonInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        if (MAX_INSTANCES <= 0) {
            return NULL;
        }
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance_count = 1;
    } else {
        instance->instance_count++;
    }
    return instance;
}

void freeSingletonInstance() {
    Singleton *instance = getSingletonInstance(0);
    if (instance->instance_count > 1) {
        instance->instance_count--;
    } else {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));
    int data = rand() % 100;
    Singleton *instance = getSingletonInstance(data);
    printf("Data: %d\n", instance->data);
    freeSingletonInstance();
    return 0;
}