#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
int instance_count = 0;
int* Singleton() {
    if (instance_count < MAX_INSTANCES) {
        static int instance = 42;
        instance_count++;
        return &instance;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));
    int* singletonInstance = Singleton();
    if (singletonInstance) {
        printf("Singleton instance value: %d\n", *singletonInstance);
    } else {
        printf("Failed to create Singleton instance\n");
    }
    return 0;
}