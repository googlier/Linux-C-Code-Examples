#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton pattern implementation
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.instance == NULL) {
        instance.instance = &instance;
    }
    return instance.instance;
}

// Factory pattern implementation
typedef struct {
    int type;
    void (*create)();
} Factory;

void createProductA() {
    Singleton* singleton = getInstance();
    singleton->data = rand() % 100;
    printf("Product A created with data: %d\n", singleton->data);
}

void createProductB() {
    Singleton* singleton = getInstance();
    singleton->data = rand() % 100;
    printf("Product B created with data: %d\n", singleton->data);
}

Factory factoryArray[2] = {{1, createProductA}, {2, createProductB}};

void* createProduct(int type) {
    for (int i = 0; i < 2; i++) {
        if (factoryArray[i].type == type) {
            factoryArray[i].create();
            return NULL;
        }
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2 + 1;
    createProduct(choice);
    return 0;
}