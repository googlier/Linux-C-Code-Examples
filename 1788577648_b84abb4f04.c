#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        if (instance == NULL) {
            return NULL;
        }
        instance->instance = instance;
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(struct Shape *);
} Shape;

typedef struct Circle {
    Shape base;
    int radius;
} Circle;

typedef struct Square {
    Shape base;
    int side;
} Square;

void drawCircle(Shape *shape) {
    Circle *circle = (Circle *)shape;
    printf("Drawing Circle with Radius: %d\n", circle->radius);
}

void drawSquare(Shape *shape) {
    Square *square = (Square *)shape;
    printf("Drawing Square with Side: %d\n", square->side);
}

Shape* createShape(char *type) {
    if (strcmp(type, "circle") == 0) {
        Circle *circle = (Circle *)malloc(sizeof(Circle));
        circle->base.draw = drawCircle;
        return (Shape *)circle;
    } else if (strcmp(type, "square") == 0) {
        Square *square = (Square *)malloc(sizeof(Square));
        square->base.draw = drawSquare;
        return (Shape *)square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Shape *circle = createShape("circle");
    Shape *square = createShape("square");

    if (circle != NULL) {
        circle->draw(circle);
    }

    if (square != NULL) {
        square->draw(square);
    }

    return 0;
}