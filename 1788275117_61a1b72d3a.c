#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern

#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance_count = 0;
    }
    instance->instance_count++;
    return instance;
}

int getInstanceCount() {
    Singleton* instance = getInstance();
    return instance->instance_count;
}

// Problem: Generate a random number and print it

int main() {
    srand(time(NULL));
    int random_number = rand();
    printf("Random Number: %d\n", random_number);
    return 0;
}