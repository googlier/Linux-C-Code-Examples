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
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance_count = 1;
    } else if (instance->instance_count < MAX_INSTANCES) {
        instance->data = data;
        instance->instance_count++;
    }
    return instance;
}

int main() {
    srand(time(0));
    int randomData = rand() % 100;
    Singleton* singletonInstance = getInstance(randomData);
    printf("Singleton Data: %d\n", singletonInstance->data);
    printf("Instance Count: %d\n", singletonInstance->instance_count);
    return 0;
}