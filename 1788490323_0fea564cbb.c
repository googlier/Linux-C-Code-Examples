#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int (*add)(int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCES) {
        instance.data = 0;
        instance.add = (int (*)(int)) &instance.data;
        instanceCount++;
    }

    return &instance;
}

int main() {
    srand(time(0));
    int value = rand() % 100;
    Singleton* singleton = getInstance();
    (*singleton->add)(value);
    printf("Singleton Data: %d\n", singleton->data);
    return 0;
}