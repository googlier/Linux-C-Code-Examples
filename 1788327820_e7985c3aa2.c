#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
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

// Factory design pattern implementation
typedef struct {
    void (*create)(void);
} Factory;

void createSingletonInstance() {
    getInstance();
}

Factory factory = {createSingletonInstance};

// Main function
int main() {
    srand(time(NULL));
    factory.create();
    printf("Singleton data: %d\n", getInstance()->data);
    return 0;
}