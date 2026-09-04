#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Factory design pattern
typedef struct {
    void (*create)(int);
} Factory;

void createObject(int data) {
    printf("Object created with data: %d\n", data);
}

Factory factory = {createObject};

int main() {
    srand(time(0));

    // Singleton pattern usage
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    // Factory pattern usage
    factory.create(rand() % 100);

    return 0;
}