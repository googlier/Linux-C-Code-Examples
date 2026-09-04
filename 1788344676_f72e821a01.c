#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand() % 100;
    }
    return instance.instance;
}

// Factory Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    void (*draw)(void);
} Circle;

typedef struct Square {
    void (*draw)(void);
} Square;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* ShapeFactory(const char* shapeType) {
    if (strcmp(shapeType, "CIRCLE") == 0) {
        Shape* circle = (Shape*)malloc(sizeof(Circle));
        circle->draw = drawCircle;
        return circle;
    } else if (strcmp(shapeType, "SQUARE") == 0) {
        Shape* square = (Shape*)malloc(sizeof(Square));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Factory Pattern Usage
    Shape* shape = ShapeFactory("CIRCLE");
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    shape = ShapeFactory("SQUARE");
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    return 0;
}