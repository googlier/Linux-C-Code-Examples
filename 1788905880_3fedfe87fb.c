#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SingletonClassName Singleton
#define SingletonInstanceClassName SingletonInstance

typedef struct SingletonInstance {
    int data;
} SingletonInstance;

typedef struct Singleton {
    struct SingletonInstance *instance;
} Singleton;

Singleton* SingletonGetInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = (SingletonInstance*)malloc(sizeof(SingletonInstance));
        instance->instance->data = rand() % 100;
    }
    return instance;
}

void SingletonSetData(int data) {
    Singleton* instance = SingletonGetInstance();
    instance->instance->data = data;
}

int SingletonGetData() {
    Singleton* instance = SingletonGetInstance();
    return instance->instance->data;
}

int main() {
    srand(time(NULL));
    SingletonSetData(42);
    printf("Data from Singleton: %d\n", SingletonGetData());
    return 0;
}