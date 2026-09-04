#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

// Singleton design pattern implementation
typedef struct {
    char* data;
} Singleton;

Singleton* singletonInstance = NULL;

Singleton* getSingletonInstance(const char* data) {
    if (singletonInstance == NULL) {
        singletonInstance = (Singleton*)malloc(sizeof(Singleton));
        singletonInstance->data = (char*)malloc((strlen(data) + 1) * sizeof(char));
        strcpy(singletonInstance->data, data);
    }
    return singletonInstance;
}

// Factory design pattern implementation
typedef struct {
    const char* type;
    void (*create)();
} Factory;

Factory* createFactory(const char* type) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->type = type;
    factory->create = (void (*)(void))malloc(sizeof(void (*)(void)));
    return factory;
}

void createProductA() {
    printf("Product A created\n");
}

void createProductB() {
    printf("Product B created\n");
}

int main() {
    srand(time(NULL));

    // Using Singleton design pattern
    Singleton* instance = getSingletonInstance("Hello, World!");
    printf("Singleton data: %s\n", instance->data);

    // Using Factory design pattern
    Factory* factory;
    int choice = rand() % 2;

    if (choice == 0) {
        factory = createFactory("Product A");
        factory->create = createProductA;
    } else {
        factory = createFactory("Product B");
        factory->create = createProductB;
    }

    factory->create();

    return 0;
}