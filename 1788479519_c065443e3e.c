#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCE) {
        instance.data = rand();
        instanceCount++;
        return &instance;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(0));

    Singleton* singleton1 = getInstance();
    Singleton* singleton2 = getInstance();

    if (singleton1 == singleton2) {
        printf("Singleton Pattern is working correctly!\n");
        printf("Data: %d\n", singleton1->data);
    } else {
        printf("Singleton Pattern is not working correctly!\n");
    }

    return 0;
}