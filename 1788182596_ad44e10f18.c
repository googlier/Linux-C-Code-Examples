#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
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

// Factory design pattern
typedef struct {
    void (*create)();
} Factory;

void createSingleton() {
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);
}

Factory factory = {
    .create = createSingleton
};

int main() {
    srand(time(NULL));
    factory.create();
    return 0;
}