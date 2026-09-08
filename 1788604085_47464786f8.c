#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance_count < MAX_INSTANCES) {
        instance.instance_count++;
    }
    return &instance;
}

void printInstanceCount() {
    Singleton* instance = getInstance();
    printf("Instance count: %d\n", instance->instance_count);
}

int main() {
    srand(time(NULL));
    int random_instance = rand() % 10;

    for (int i = 0; i < random_instance; i++) {
        printInstanceCount();
    }

    return 0;
}