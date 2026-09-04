#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct Singleton {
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
typedef struct Shape {
    void (*draw)();
} Shape;

typedef struct Circle {
    void (*draw)();
} Circle;

typedef struct Square {
    void (*draw)();
} Square;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "CIRCLE") == 0) {
        Circle* circle = (Circle*)malloc(sizeof(Circle));
        circle->draw = drawCircle;
        return (Shape*)circle;
    } else if (strcmp(shapeType, "SQUARE") == 0) {
        Square* square = (Square*)malloc(sizeof(Square));
        square->draw = drawSquare;
        return (Shape*)square;
    }
    return NULL;
}

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    // Factory Pattern Usage
    char shapeType[] = "CIRCLE"; // Can be "SQUARE" as well
    Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    return 0;
}