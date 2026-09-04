#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instance_count = 0;
    if (instance_count < MAX_INSTANCE) {
        instance_count++;
        instance.data = rand() % 100;
    }
    return &instance;
}

void displayData(Singleton* instance) {
    printf("Data: %d\n", instance->data);
}

int main() {
    srand(time(NULL));

    Singleton* instance1 = getInstance();
    displayData(instance1);

    Singleton* instance2 = getInstance();
    displayData(instance2);

    if (instance1 == instance2) {
        printf("Both instances are the same.\n");
    } else {
        printf("Instances are different.\n");
    }

    return 0;
}