#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
    int instance_count;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton instance;
    if (instance.instance_count < MAX_INSTANCES) {
        instance.value = rand() % 100;
        instance.instance_count++;
    }
    return &instance;
}

int main() {
    srand(time(NULL));
    Singleton* instance = getSingletonInstance();
    printf("Singleton Value: %d\n", instance->value);
    return 0;
}