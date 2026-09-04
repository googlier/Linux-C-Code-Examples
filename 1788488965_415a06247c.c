#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonClassName Singleton
#define SingletonInstanceName instance

#define SingletonClassName Singleton
#define SingletonInstanceName instance

static Singleton *SingletonInstanceName = NULL;

Singleton* SingletonGetInstance() {
    if (SingletonInstanceName == NULL) {
        SingletonInstanceName = (Singleton*)malloc(sizeof(Singleton));
        if (SingletonInstanceName == NULL) {
            return NULL;
        }
        SingletonInstanceName->data = rand() % 100;
    }
    return SingletonInstanceName;
}

void SingletonSetData(int data) {
    Singleton* instance = SingletonGetInstance();
    if (instance != NULL) {
        instance->data = data;
    }
}

int SingletonGetData() {
    Singleton* instance = SingletonGetInstance();
    if (instance != NULL) {
        return instance->data;
    }
    return -1;
}

int main() {
    srand(time(NULL));
    SingletonSetData(42);
    printf("Singleton Data: %d\n", SingletonGetData());
    return 0;
}