#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int instance_count;
    int data;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton instance;
    if (instance.instance_count < MAX_INSTANCES) {
        instance.instance_count++;
        instance.data = rand() % 100;
    }
    return &instance;
}

void printSingletonData() {
    Singleton* instance = getSingletonInstance();
    printf("Singleton Data: %d\n", instance->data);
}

int main() {
    srand(time(0));

    // Create multiple instances and print data
    for (int i = 0; i < 5; i++) {
        printSingletonData();
    }

    return 0;
}