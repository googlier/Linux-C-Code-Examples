#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_INSTANCES];
    static int count = 0;

    if (count < MAX_INSTANCES) {
        instances[count].data = rand();
        count++;
    }

    return instances;
}

int main() {
    srand(time(0));

    Singleton* instance = getInstance();
    printf("Singleton Data: %d\n", instance->data);

    return 0;
}