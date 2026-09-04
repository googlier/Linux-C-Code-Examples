#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// Singleton structure
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

// Get instance function
Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = instance;
        instance->data = rand() % 100;
    }
    return instance;
}

// Main function to demonstrate Singleton pattern
int main() {
    srand(time(NULL));
    Singleton* s1 = getInstance();
    Singleton* s2 = getInstance();
    printf("Data in s1: %d\n", s1->data);
    printf("Data in s2: %d\n", s2->data);
    printf("Address of s1: %p\n", (void*)s1);
    printf("Address of s2: %p\n", (void*)s2);
    if (s1 == s2) {
        printf("Both s1 and s2 point to the same instance\n");
    } else {
        printf("Error: s1 and s2 point to different instances\n");
    }
    return 0;
}