#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
static int instance_count = 0;

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    if (instance_count >= MAX_INSTANCES) {
        printf("Singleton instance already created.\n");
        return NULL;
    }
    Singleton *singleton = (Singleton *)malloc(sizeof(Singleton));
    if (singleton == NULL) {
        printf("Memory allocation failed.\n");
        return NULL;
    }
    singleton->data = rand() % 100;
    singleton->instance = singleton;
    instance_count++;
    return singleton;
}

int main() {
    srand(time(0));
    Singleton *singleton1 = getInstance();
    Singleton *singleton2 = getInstance();

    if (singleton1 != NULL && singleton2 != NULL) {
        printf("Singleton Data 1: %d\n", singleton1->data);
        printf("Singleton Data 2: %d\n", singleton2->data);
        if (singleton1 == singleton2) {
            printf("Both instances are the same.\n");
        } else {
            printf("Instances are different.\n");
        }
    }

    return 0;
}