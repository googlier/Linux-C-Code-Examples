#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern

// Singleton class
typedef struct {
    int value;
} Singleton;

// Global variable to hold the single instance
Singleton* singletonInstance = NULL;

// Function to create a new instance or return the existing one
Singleton* getInstance(int initialValue) {
    if (singletonInstance == NULL) {
        singletonInstance = (Singleton*)malloc(sizeof(Singleton));
        singletonInstance->value = initialValue;
    }
    return singletonInstance;
}

// Function to set the value of the Singleton instance
void setValue(Singleton* instance, int newValue) {
    instance->value = newValue;
}

// Function to get the value of the Singleton instance
int getValue(Singleton* instance) {
    return instance->value;
}

int main() {
    srand(time(0));
    int initialValue = rand() % 100;
    Singleton* instance = getInstance(initialValue);
    printf("Initial Value: %d\n", getValue(instance));

    setValue(instance, rand() % 100);
    printf("New Value: %d\n", getValue(instance));

    return 0;
}