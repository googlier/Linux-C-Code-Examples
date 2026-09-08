#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

// Singleton structure
typedef struct {
    int data;
} Singleton;

// Global instance of Singleton
Singleton *instance = NULL;

// Singleton creation function
Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        instance->data = rand() % 100;
    }
    return instance;
}

// Main function to demonstrate Singleton
int main() {
    srand(time(0));
    Singleton* s1 = getInstance();
    Singleton* s2 = getInstance();
    if (s1 == s2) {
        printf("Singleton pattern works: Both s1 and s2 point to the same instance\n");
        printf("Data in s1: %d\n", s1->data);
    } else {
        printf("Singleton pattern failed: s1 and s2 are different instances\n");
    }
    free(instance);
    return 0;
}