#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
int instance_count = 0;

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    if (instance_count < MAX_INSTANCES) {
        instance_count++;
        Singleton* instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        return instance;
    } else {
        return NULL;
    }
}

// Factory Design Pattern
typedef struct Factory {
    Singleton* (*createInstance)();
} Factory;

Factory factory = {getInstance};

// Problem: Implement a program that generates a random number between 1 and 100, creates a Singleton instance with this number, and then uses a Factory to retrieve and print the data from the Singleton instance.

int main() {
    srand(time(0));

    Singleton* instance = factory.createInstance();
    if (instance != NULL) {
        printf("Singleton data: %d\n", instance->data);
        free(instance);
    } else {
        printf("Failed to create Singleton instance.\n");
    }

    return 0;
}