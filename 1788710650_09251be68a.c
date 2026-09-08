#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

Singleton* instance = NULL;

Singleton* getInstance(int data) {
    if (instance == NULL && MAX_INSTANCE > 0) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        MAX_INSTANCE--;
    }
    return instance;
}

// Problem: Generate a random number and ensure only one instance of it is created using the Singleton pattern.

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100;
    Singleton* singletonInstance = getInstance(randomNumber);
    
    if (singletonInstance != NULL) {
        printf("Singleton data: %d\n", singletonInstance->data);
    } else {
        printf("Failed to create singleton instance.\n");
    }
    
    return 0;
}