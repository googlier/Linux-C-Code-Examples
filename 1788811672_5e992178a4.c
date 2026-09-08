#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Design Pattern: Singleton

// Singleton structure
typedef struct {
    int data;
} Singleton;

// Global pointer to the instance
Singleton* instance = NULL;

// Function to get the instance of Singleton
Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0; // Initialize data
    }
    return instance;
}

// Function to set data in Singleton
void setData(int value) {
    getInstance()->data = value;
}

// Function to get data from Singleton
int getData() {
    return getInstance()->data;
}

int main() {
    // Set data in Singleton
    setData(42);

    // Get data from Singleton
    printf("Data in Singleton: %d\n", getData());

    return 0;
}