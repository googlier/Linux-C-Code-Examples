#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % MAX;
        instance.instance = &instance;
        initialized = 1;
    }
    return instance.instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

typedef struct Circle {
    Shape shape;
} Circle;

typedef struct Square {
    Shape shape;
} Square;

void drawCircle(Shape *shape) {
    Circle *circle = (Circle*)shape;
    printf("Drawing Circle with value: %d\n", getInstance()->value);
}

void drawSquare(Shape *shape) {
    Square *square = (Square*)shape;
    printf("Drawing Square with value: %d\n", getInstance()->value);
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
    Shape *shapes[MAX];
    int numShapes = rand() % 10 + 1;

    for (int i = 0; i < numShapes; i++) {
        char type = rand() % 2 ? 'C' : 'S';
        shapes[i] = createShape(type);
    }

    for (int i = 0; i < numShapes; i++) {
        shapes[i]->draw(shapes[i]);
    }

    for (int i = 0; i < numShapes; i++) {
        free(shapes[i]);
    }

    return 0;
}