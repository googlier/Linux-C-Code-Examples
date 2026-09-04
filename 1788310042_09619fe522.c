#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data[MAX_OBJECTS];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        srand(time(NULL));
        for (int i = 0; i < MAX_OBJECTS; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.count = MAX_OBJECTS;
        initialized = 1;
    }

    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    int (*createObject)();
} Factory;

int createObjectA() {
    return rand() % 100;
}

int createObjectB() {
    return rand() % 200;
}

Factory factoryA = {createObjectA};
Factory factoryB = {createObjectB};

int main() {
    Singleton* singleton = getInstance();
    printf("Singleton Data: ");
    for (int i = 0; i < singleton->count; i++) {
        printf("%d ", singleton->data[i]);
    }
    printf("\n");

    int (*createObjectFunc)();
    if (rand() % 2 == 0) {
        createObjectFunc = factoryA.createObject;
    } else {
        createObjectFunc = factoryB.createObject;
    }

    int object = createObjectFunc();
    printf("Created Object: %d\n", object);

    return 0;
}