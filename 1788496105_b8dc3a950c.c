#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)(void);
} Factory;

void createA() {
    printf("Creating instance A\n");
}

void createB() {
    printf("Creating instance B\n");
}

Factory factory[] = {createA, createB};

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    // Factory Pattern Usage
    int choice = rand() % 2;
    factory[choice]();

    return 0;
}