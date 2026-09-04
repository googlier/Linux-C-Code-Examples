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
    void (*generate)();
} Shape;

void drawCircle() {
    printf("Drawing a circle\n");
}

void drawSquare() {
    printf("Drawing a square\n");
}

Shape* createShape(char shapeType) {
    if (shapeType == 'C') {
        return (Shape*)drawCircle;
    } else if (shapeType == 'S') {
        return (Shape*)drawSquare;
    }
    return NULL;
}

int main() {
    srand(time(0));
    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    char shapeType;
    printf("Enter shape type (C for Circle, S for Square): ");
    scanf(" %c", &shapeType);
    Shape* shape = createShape(shapeType);
    if (shape) {
        ((void(*)())shape)();
    } else {
        printf("Invalid shape type\n");
    }

    return 0;
}