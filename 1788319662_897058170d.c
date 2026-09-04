#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(0));
    Singleton* singleton1 = getInstance();
    Singleton* singleton2 = getInstance();
    printf("Data in singleton1: %d\n", singleton1->data);
    printf("Data in singleton2: %d\n", singleton2->data);
    if (singleton1 == singleton2) {
        printf("Both variables point to the same instance.\n");
    } else {
        printf("Different instances.\n");
    }
    return 0;
}