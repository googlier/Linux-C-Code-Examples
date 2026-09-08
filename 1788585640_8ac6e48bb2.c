#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    static int count = 0;

    if (instance == NULL && count < MAX_INSTANCE) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        count++;
    }
    return instance;
}

void freeInstance(Singleton *instance) {
    if (instance != NULL) {
        free(instance);
    }
}

int main() {
    srand(time(0));

    Singleton *singleton1 = getInstance();
    Singleton *singleton2 = getInstance();

    printf("Singleton1 data: %d\n", singleton1->data);
    printf("Singleton2 data: %d\n", singleton2->data);

    if (singleton1 == singleton2) {
        printf("Both instances are the same\n");
    } else {
        printf("Different instances\n");
    }

    freeInstance(singleton1);
    freeInstance(singleton2);

    return 0;
}