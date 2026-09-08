#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Design Pattern: Singleton

// Singleton structure
typedef struct {
    int value;
} Singleton;

// Global instance of Singleton
Singleton* instance = NULL;

// Function to get the instance of Singleton
Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
    }
    return instance;
}

// Function to set the value of Singleton
void setValue(int value) {
    getInstance()->value = value;
}

// Function to get the value of Singleton
int getValue() {
    return getInstance()->value;
}

// Main function to demonstrate Singleton
int main() {
    setValue(42);
    printf("Singleton value: %d\n", getValue());
    free(instance);
    return 0;
}