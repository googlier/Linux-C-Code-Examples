#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// Singleton struct
typedef struct {
    int value;
} Singleton;

// Global instance of Singleton
Singleton* instance = NULL;

// Function to get the Singleton instance
Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        instance->value = rand() % 100;
    }
    return instance;
}

// Function to print the value of the Singleton instance
void printValue() {
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
}

int main() {
    srand(time(0));
    printValue();
    return 0;
}