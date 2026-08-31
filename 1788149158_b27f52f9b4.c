#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
// Problem: Implement a Singleton class that provides a single instance of a resource.

#define MAX_INSTANCES 5

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_INSTANCES] = {0};
    static int count = 0;

    if (count < MAX_INSTANCES) {
        return &instances[count++];
    } else {
        printf("Max instances reached\n");
        return NULL;
    }
}

int main() {
    srand(time(0));

    int instanceCount = rand() % MAX_INSTANCES;
    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    if (instance1 && instance2) {
        instance1->data = 42;
        printf("Instance 1 data: %d\n", instance1->data);
        printf("Instance 2 data: %d\n", instance2->data);
    }

    return 0;
}