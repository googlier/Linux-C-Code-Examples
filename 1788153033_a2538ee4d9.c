#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Pattern
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

void drawCircle() {
    printf("Drawing a Circle\n");
}

void drawSquare() {
    printf("Drawing a Square\n");
}

Shape* getShape(char type) {
    if (type == 'C') {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (type == 'S') {
        Shape* square = (Shape*)malloc(sizeof(Shape));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

int main() {
    srand(time(0));
    char shapeType = 'C' + rand() % 2;

    Shape* shape = getShape(shapeType);
    shape->draw();
    free(shape);

    return 0;
}