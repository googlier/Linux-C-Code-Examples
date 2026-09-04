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

Singleton* getSingleton() {
    if (instance_count < MAX_INSTANCES) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->data = rand() % 100;
        }
        instance_count++;
    }
    return instance;
}

void freeSingleton() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        instance_count = 0;
    }
}

// Problem: Generate a random number between 1 and 100 and store it in a Singleton instance
int main() {
    srand(time(NULL));
    Singleton* singleton = getSingleton();
    printf("Random number in Singleton: %d\n", singleton->data);
    freeSingleton();
    return 0;
}