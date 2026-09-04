#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instance.data = rand() % 100;
        instanceCount++;
    }
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)(void);
} Factory;

typedef void (*ProductFactoryMethod)(void);

void createProductA(void) {
    printf("Product A created\n");
}

void createProductB(void) {
    printf("Product B created\n");
}

ProductFactoryMethod getFactoryMethod(char* type) {
    if (strcmp(type, "A") == 0) {
        return createProductA;
    } else if (strcmp(type, "B") == 0) {
        return createProductB;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    // Factory Method Pattern Usage
    char type = 'A' + rand() % 2;
    Factory factory = {getFactoryMethod(&type)};
    factory.create();

    return 0;
}