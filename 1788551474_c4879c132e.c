#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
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

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
} Circle;

typedef struct Square {
    Shape shape;
} Square;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(char type) {
    if (type == 'C') {
        Circle *circle = (Circle*)malloc(sizeof(Circle));
        circle->shape.draw = drawCircle;
        return (Shape*)circle;
    } else if (type == 'S') {
        Square *square = (Square*)malloc(sizeof(Square));
        square->shape.draw = drawSquare;
        return (Shape*)square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton *singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Factory Pattern Usage
    char shapeType = 'C'; // Change to 'S' for Square
    Shape *shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
    }

    return 0;
}