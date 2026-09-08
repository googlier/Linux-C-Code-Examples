#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Function to demonstrate the use of Singleton
void displayData() {
    Singleton *s = getInstance();
    printf("Data: %d\n", s->data);
}

int main() {
    srand(time(NULL));
    displayData();
    displayData();
    return 0;
}