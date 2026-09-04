#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonClassName Singleton
#define SingletonInstanceName instance

typedef struct SingletonStruct {
    int value;
} Singleton;

Singleton* SingletonInstanceName = NULL;

Singleton* GetSingletonInstance() {
    if (SingletonInstanceName == NULL) {
        SingletonInstanceName = (Singleton*)malloc(sizeof(Singleton));
        SingletonInstanceName->value = rand() % 100;
    }
    return SingletonInstanceName;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = GetSingletonInstance();
    printf("Singleton value: %d\n", singleton->value);
    return 0;
}