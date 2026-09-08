#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing a Circle\n");
}

void drawSquare(void) {
    printf("Drawing a Square\n");
}

Shape* shapeFactory(char type) {
    if (type == 'C') {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
        return shape;
    } else if (type == 'S') {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawSquare;
        return shape;
    } else {
        return NULL;
    }
}

int main(void) {
    srand(time(NULL));
    char shapeType = 'C' + rand() % 2;

    Shape* shape = shapeFactory(shapeType);
    if (shape) {
        shape->draw();
        free(shape);
    } else {
        printf("Unknown shape type\n");
    }

    return 0;
}