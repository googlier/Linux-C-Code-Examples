#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

// Singleton Class
typedef struct {
    int value;
} Singleton;

// Global instance of Singleton
Singleton* instance = NULL;

// Function to get the instance of Singleton
Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Main function
int main() {
    srand(time(0));
    Singleton* s = getInstance();
    printf("Singleton Value: %d\n", s->value);
    return 0;
}