#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

typedef struct Circle {
    Shape shape;
    int radius;
} Circle;

typedef struct Square {
    Shape shape;
    int side;
} Square;

void drawCircle(Shape* shape) {
    Circle* circle = (Circle*)shape;
    printf("Drawing Circle with radius %d\n", circle->radius);
}

void drawSquare(Shape* shape) {
    Square* square = (Square*)shape;
    printf("Drawing Square with side %d\n", square->side);
}

Shape* createShape(char type, int value) {
    if (type == 'c') {
        Circle* circle = (Circle*)malloc(sizeof(Circle));
        circle->shape.draw = drawCircle;
        circle->radius = value;
        return (Shape*)circle;
    } else if (type == 's') {
        Square* square = (Square*)malloc(sizeof(Square));
        square->shape.draw = drawSquare;
        square->side = value;
        return (Shape*)square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance(42);
    printf("Singleton Data: %d\n", singleton->data);

    Shape* shapes[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        if (i % 2 == 0) {
            shapes[i] = createShape('c', rand() % 10 + 1);
        } else {
            shapes[i] = createShape('s', rand() % 10 + 1);
        }
    }

    for (int i = 0; i < ARRAY_SIZE; i++) {
        shapes[i]->draw(shapes[i]);
        free(shapes[i]);
    }

    return 0;
}