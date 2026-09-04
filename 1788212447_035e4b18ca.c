#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
} Singleton;

static Singleton* instance = NULL;
static int instance_count = 0;

Singleton* getSingletonInstance() {
    if (instance_count < MAX_INSTANCES) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->value = rand() % 100;
        }
        instance_count++;
        return instance;
    }
    return NULL;
}

void resetSingletonInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        instance_count = 0;
    }
}

// Problem: Generate a random number between 1 and 100, store it in a singleton instance, and print it.

int main() {
    srand(time(NULL));
    Singleton* mySingleton = getSingletonInstance();
    if (mySingleton != NULL) {
        printf("Random number stored in singleton instance: %d\n", mySingleton->value);
    } else {
        printf("Failed to get singleton instance\n");
    }
    resetSingletonInstance();
    return 0;
}