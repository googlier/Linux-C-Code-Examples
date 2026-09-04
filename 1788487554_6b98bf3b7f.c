#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance_count < MAX_INSTANCES) {
        instance.instance_count++;
        instance.value = rand() % 100;
    }
    return &instance;
}

// Problem: Generate a random number between 1 and 100 and store it in a Singleton instance

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Random number: %d\n", singleton->value);
    return 0;
}