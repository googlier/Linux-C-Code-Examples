#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getSingletonInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory design pattern
typedef struct Factory {
    struct Singleton* (*createInstance)();
} Factory;

Factory factory = {
    .createInstance = getSingletonInstance
};

int main() {
    srand(time(0));
    struct Singleton *singleton = factory.createInstance();
    printf("Singleton Data: %d\n", singleton->data);
    return 0;
}