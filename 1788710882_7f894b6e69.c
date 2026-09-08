#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Method Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape base;
    void draw() {
        printf("Drawing Circle\n");
    }
} Circle;

typedef struct Square {
    Shape base;
    void draw() {
        printf("Drawing Square\n");
    }
} Square;

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        static Circle circle;
        return (Shape*)&circle;
    } else if (strcmp(shapeType, "square") == 0) {
        static Square square;
        return (Shape*)&square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    char shapeType[10];
    if (rand() % 2 == 0) {
        strcpy(shapeType, "circle");
    } else {
        strcpy(shapeType, "square");
    }

    Shape* shape = createShape(shapeType);
    if (shape) {
        shape->draw();
    } else {
        printf("Invalid shape type\n");
    }

    return 0;
}