#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

static Singleton* instance = NULL;
static int instance_count = 0;

Singleton* getSingletonInstance() {
    if (instance_count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance_count++;
    }
    return instance;
}

void destroySingletonInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        instance_count = 0;
    }
}

// Problem: Generate a random number and store it in a Singleton instance
int main() {
    srand(time(0));
    Singleton* singleton = getSingletonInstance();
    printf("Singleton data: %d\n", singleton->data);
    destroySingletonInstance();
    return 0;
}