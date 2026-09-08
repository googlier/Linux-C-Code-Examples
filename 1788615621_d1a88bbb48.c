#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_INSTANCES];
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instances[count].data = rand() % 100;
        count++;
    }
    return instances;
}

// Problem: Generate a random number between 1 and 100 and print it only once using Singleton

int main() {
    srand(time(0));
    Singleton* instance = getInstance();
    printf("Random number: %d\n", instance->data);
    return 0;
}