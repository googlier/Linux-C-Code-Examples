#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a simple Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

Singleton *getInstance() {
    static Singleton instance;
    static int instanceCreated = 0;

    if (instanceCreated < MAX_INSTANCE) {
        instance.data = rand() % 100;
        instanceCreated++;
    }

    return &instance;
}

void displayData() {
    Singleton *singleton = getInstance();
    printf("Data: %d\n", singleton->data);
}

int main() {
    displayData();
    return 0;
}