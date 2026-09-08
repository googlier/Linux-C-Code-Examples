#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }

    return &instance;
}

int main() {
    srand(time(NULL));

    // Create multiple instances to demonstrate Singleton
    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    printf("Instance1 Data: %d\n", instance1->data);
    printf("Instance2 Data: %d\n", instance2->data);

    // Check if both instances point to the same memory location
    if (instance1 == instance2) {
        printf("Singleton Design Pattern Verified\n");
    } else {
        printf("Singleton Design Pattern Failed\n");
    }

    return 0;
}