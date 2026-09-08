#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
#define SingletonClassName Singleton
#define SingletonInstanceName instance
#define SingletonNew() (SingletonInstanceName = (SingletonClassName*)malloc(sizeof(SingletonClassName)), SingletonInstanceName->init())

typedef struct Singleton {
    int data;
    struct Singleton* (*init)();
    struct Singleton* (*getInstance)();
} SingletonClassName;

struct Singleton* SingletonInstanceName;

struct Singleton* Singleton_new() {
    struct Singleton* instance = malloc(sizeof(struct Singleton));
    instance->data = 0;
    instance->init = Singleton_new;
    instance->getInstance = Singleton_getInstance;
    return instance;
}

struct Singleton* Singleton_getInstance() {
    if (SingletonInstanceName == NULL) {
        SingletonInstanceName = Singleton_new();
    }
    return SingletonInstanceName;
}

int main() {
    srand(time(NULL));

    int numbers[SIZE];
    for (int i = 0; i < SIZE; i++) {
        numbers[i] = rand() % 100;
    }

    struct Singleton* singleton = Singleton_getInstance();
    singleton->data = numbers[0];

    for (int i = 1; i < SIZE; i++) {
        if (numbers[i] > singleton->data) {
            singleton->data = numbers[i];
        }
    }

    printf("Largest number: %d\n", singleton->data);

    return 0;
}