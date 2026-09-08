#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
} Object;

typedef struct {
    Object* objects[MAX_OBJECTS];
    int count;
} Singleton;

Singleton* singletonInstance = NULL;

Singleton* SingletonGetInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = (Singleton*)malloc(sizeof(Singleton));
        singletonInstance->count = 0;
    }
    return singletonInstance;
}

void AddObject(Singleton* singleton, int data) {
    if (singleton->count < MAX_OBJECTS) {
        singleton->objects[singleton->count++] = (Object*)malloc(sizeof(Object));
        singleton->objects[singleton->count-1]->data = data;
    }
}

void FreeSingleton() {
    for (int i = 0; i < singletonInstance->count; i++) {
        free(singletonInstance->objects[i]);
    }
    free(singletonInstance);
    singletonInstance = NULL;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = SingletonGetInstance();
    for (int i = 0; i < 15; i++) {
        int data = rand() % 100;
        AddObject(singleton, data);
    }

    printf("Data stored in Singleton: ");
    for (int i = 0; i < singleton->count; i++) {
        printf("%d ", singleton->objects[i]->data);
    }
    printf("\n");

    FreeSingleton();

    return 0;
}