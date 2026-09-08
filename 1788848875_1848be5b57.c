#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory Pattern
typedef struct {
    void (*create)(int);
} Shape;

void createCircle(int radius) {
    printf("Circle created with radius %d\n", radius);
}

void createSquare(int side) {
    printf("Square created with side %d\n", side);
}

Shape shapes[] = { { createCircle }, { createSquare } };

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    // Factory Pattern Usage
    int shapeType = rand() % 2;
    shapes[shapeType].create(rand() % 10 + 1);

    return 0;
}