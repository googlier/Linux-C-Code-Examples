#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int instances;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instances < MAX_INSTANCES) {
        instance.instances++;
        instance.data = rand() % 100;
    }
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*print)();
} Shape;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* createShape(int shapeType) {
    if (shapeType == 1) {
        return (Shape*)drawCircle;
    } else if (shapeType == 2) {
        return (Shape*)drawSquare;
    }
    return NULL;
}

int main() {
    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Method Pattern Usage
    Shape* circle = createShape(1);
    Shape* square = createShape(2);
    if (circle) {
        ((void (*)())circle)();
    }
    if (square) {
        ((void (*)())square)();
    }

    return 0;
}