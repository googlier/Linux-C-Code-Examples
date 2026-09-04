#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*createInstance)(void);
} Factory;

void createSingletonInstance() {
    getInstance();
}

Factory factory = {
    createSingletonInstance
};

int main() {
    srand(time(NULL));
    factory.createInstance();
    printf("Random data: %d\n", getInstance()->data);
    return 0;
}