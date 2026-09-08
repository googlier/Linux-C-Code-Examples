#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton design pattern implementation
typedef struct {
    int data;
    int (*get_data)(void);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        instance.get_data = &getInstance->data;
        initialized = 1;
    }
    return &instance;
}

// Factory design pattern implementation
typedef struct {
    void (*create)(void);
} Factory;

void createSingletonInstance() {
    getInstance();
}

Factory factory = {createSingletonInstance};

int main() {
    srand(time(0));
    factory.create();
    Singleton* singleton = getInstance();
    printf("Random Number: %d\n", singleton->data);
    return 0;
}