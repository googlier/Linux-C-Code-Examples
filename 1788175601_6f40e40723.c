#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton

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

// Function to demonstrate the Singleton pattern
void useSingleton() {
    Singleton *s1 = getInstance();
    Singleton *s2 = getInstance();
    printf("Data in s1: %d\n", s1->data);
    printf("Data in s2: %d\n", s2->data);
    printf("Address of s1: %p\n", (void*)s1);
    printf("Address of s2: %p\n", (void*)s2);
}

int main() {
    srand(time(0));
    useSingleton();
    return 0;
}