#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int newData) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = newData;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Factory {
    Singleton* (*createInstance)(int);
} Factory;

Factory factory = {
    .createInstance = getInstance
};

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;
    Singleton* singleton = factory.createInstance(randomData);
    printf("Singleton data: %d\n", singleton->data);
    return 0;
}