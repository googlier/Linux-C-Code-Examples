#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int instance_count;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL && instance_count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance_count = 1;
    } else if (instance != NULL) {
        instance->data = data;
        instance->instance_count++;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;

    Singleton* instance1 = getInstance(randomData);
    printf("Instance 1 Data: %d\n", instance1->data);
    printf("Instance 1 Count: %d\n", instance1->instance_count);

    Singleton* instance2 = getInstance(randomData);
    printf("Instance 2 Data: %d\n", instance2->data);
    printf("Instance 2 Count: %d\n", instance2->instance_count);

    freeInstance();

    return 0;
}