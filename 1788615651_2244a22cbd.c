#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

// Problem: Generate a random number and store it in the Singleton instance's data
int main() {
    srand(time(NULL));
    getInstance()->data = rand();
    printf("Random number stored in Singleton instance: %d\n", getInstance()->data);
    return 0;
}