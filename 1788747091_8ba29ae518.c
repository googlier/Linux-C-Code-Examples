#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
    int initialized;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (!instance.initialized) {
        instance.value = rand() % 100;
        instance.initialized = 1;
    }
    return &instance;
}

// Factory Pattern
typedef struct {
    void (*create)(void);
} Factory;

void createProductA() {
    printf("Product A created\n");
}

void createProductB() {
    printf("Product B created\n");
}

Factory factories[] = { {createProductA}, {createProductB} };

// Observer Pattern
typedef struct {
    void (*update)(int);
} Observer;

void updateObserverA(int value) {
    printf("Observer A: %d\n", value);
}

void updateObserverB(int value) {
    printf("Observer B: %d\n", value);
}

Observer observers[] = { {updateObserverA}, {updateObserverB} };

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    int choice = rand() % 2;
    factories[choice].create();

    int value = singleton->value;
    for (int i = 0; i < 2; i++) {
        observers[i].update(value);
    }

    return 0;
}