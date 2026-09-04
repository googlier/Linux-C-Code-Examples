#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Method Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
    void (*draw)(void);
} Circle;

typedef struct Square {
    Shape shape;
    void (*draw)(void);
} Square;

void drawCircle(void) {
    printf("Drawing a Circle\n");
}

void drawSquare(void) {
    printf("Drawing a Square\n");
}

Shape* createCircle(void) {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->shape.draw = drawCircle;
    return (Shape*)circle;
}

Shape* createSquare(void) {
    Square* square = (Square*)malloc(sizeof(Square));
    square->shape.draw = drawSquare;
    return (Shape*)square;
}

// Factory function
Shape* createShape(char shapeType) {
    if (shapeType == 'c') {
        return createCircle();
    } else if (shapeType == 's') {
        return createSquare();
    }
    return NULL;
}

int main(void) {
    srand(time(NULL));
    char shapeType = (rand() % 2 == 0) ? 'c' : 's';
    Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }
    return 0;
}