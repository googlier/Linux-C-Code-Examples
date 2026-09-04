#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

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

    printf("Data in Singleton1: %d\n", singleton1->data);
    printf("Data in Singleton2: %d\n", singleton2->data);

    if (singleton1 == singleton2) {
        printf("Both Singleton instances point to the same memory location.\n");
    } else {
        printf("Singleton instances point to different memory locations.\n");
    }

    free(singleton1);
    free(singleton2);

    return 0;
}