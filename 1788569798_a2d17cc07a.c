#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

// Singleton pattern
typedef struct {
    int data;
} Singleton;

Singleton* getSingleton() {
    static Singleton instance;
    instance.data = rand() % ARRAY_SIZE;
    return &instance;
}

// Factory pattern
typedef struct {
    void (*create)();
} Factory;

void createObject() {
    Singleton* singleton = getSingleton();
    printf("Singleton data: %d\n", singleton->data);
}

Factory factory = {createObject};

int main() {
    srand(time(NULL));
    factory.create();
    return 0;
}