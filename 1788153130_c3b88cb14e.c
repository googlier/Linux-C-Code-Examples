#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

// Singleton structure
typedef struct {
    int data;
} Singleton;

// Global variable to hold the instance of Singleton
Singleton* instance = NULL;

// Function to create a new instance of Singleton
Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        instance->data = 0;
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
    srand(time(NULL));
    int randomValue = rand() % 100;

    setData(randomValue);
    printf("Random value set in Singleton: %d\n", getData());

    return 0;
}