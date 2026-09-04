#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    int instance_count;
    struct Singleton *instance[MAX_INSTANCES];
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    static int instance_count = 0;
    if (instance == NULL && instance_count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance_count = instance_count;
        instance->instance[instance_count++] = instance;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;
    Singleton* singletonInstance = getInstance(randomData);
    printf("Singleton Data: %d\n", singletonInstance->data);
    return 0;
}