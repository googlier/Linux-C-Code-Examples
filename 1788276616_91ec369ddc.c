#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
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
    srand(time(NULL));
    Singleton* singleton1 = getInstance();
    Singleton* singleton2 = getInstance();

    if (singleton1 == singleton2) {
        printf("Singleton pattern works! Both instances point to the same memory address.\n");
    } else {
        printf("Singleton pattern failed! Instances point to different memory addresses.\n");
    }

    printf("Data in singleton: %d\n", singleton1->data);

    free(singleton1);
    free(singleton2);

    return 0;
}