#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

static Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        if (MAX_INSTANCE > 0) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            if (instance == NULL) {
                fprintf(stderr, "Memory allocation failed\n");
                exit(1);
            }
            instance->data = rand() % 100;
            MAX_INSTANCE--;
        } else {
            fprintf(stderr, "Singleton instance already created\n");
        }
    }
    return instance;
}

void deleteInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Problem: Generate a random number between 1 and 100 and store it in a singleton instance
int main() {
    srand(time(NULL));
    Singleton* singletonInstance = getInstance();
    printf("Random number in singleton instance: %d\n", singletonInstance->data);
    deleteInstance();
    return 0;
}