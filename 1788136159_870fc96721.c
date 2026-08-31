```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instance_count = 0;
    if (instance_count < MAX_INSTANCE) {
        instance_count++;
        instance.data = rand() % 100;
        return &instance;
    }
    return NULL;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
    void drawCircle();
} Circle;

typedef struct Square {
    Shape shape;
    void drawSquare();
} Square;

void drawCircle() {
    printf("Drawing a Circle\n");
}

void drawSquare() {
    printf("Drawing a Square\n");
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
    Singleton *singleton = getInstance();
    if (singleton != NULL) {
        printf("Singleton Data: %d\n", singleton->data);
    }

    Shape *shape = createShape('C');
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    shape = createShape('S');
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    return 0;
}
```