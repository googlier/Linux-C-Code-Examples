#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
static int instance_count = 0;

int* getInstance() {
    if (instance_count < MAX_INSTANCES) {
        static int instance = rand();
        instance_count++;
        return &instance;
    }
    return NULL;
}

void freeInstance(int* instance) {
    if (instance_count > 0) {
        instance_count--;
    }
}

int main() {
    srand(time(NULL));

    int* instance1 = getInstance();
    int* instance2 = getInstance();
    int* instance3 = getInstance();

    printf("Instance 1: %d\n", *instance1);
    printf("Instance 2: %d\n", *instance2);
    printf("Instance 3: %d\n", *instance3);

    freeInstance(instance1);
    freeInstance(instance2);
    freeInstance(instance3);

    return 0;
}