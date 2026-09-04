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
        instance->instance = instance;
        instance->data = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(0));
    Singleton* singleton1 = getInstance();
    Singleton* singleton2 = getInstance();

    printf("Singleton Data: %d\n", singleton1->data);
    printf("Singleton Instance: %p\n", singleton1->instance);
    printf("Singleton2 Instance: %p\n", singleton2->instance);

    if (singleton1 == singleton2) {
        printf("Both instances are the same.\n");
    } else {
        printf("Instances are different.\n");
    }

    free(singleton1);
    return 0;
}