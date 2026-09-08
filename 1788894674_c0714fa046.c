#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonClassName Singleton
#define SingletonClassNameNew SingletonNew
#define SingletonClassNameDelete SingletonDelete
#define SingletonClassNameGetInstance SingletonGetInstance

typedef struct Singleton {
    int data;
} Singleton;

Singleton* SingletonNew(int data) {
    return (Singleton*)malloc(sizeof(Singleton));
}

void SingletonDelete(Singleton* instance) {
    free(instance);
}

Singleton* SingletonGetInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = SingletonNew(data);
    }
    return instance;
}

int main() {
    srand(time(0));
    int randomData = rand() % 100;

    Singleton* singleton = SingletonGetInstance(randomData);
    printf("Singleton data: %d\n", singleton->data);

    SingletonDelete(singleton);

    return 0;
}