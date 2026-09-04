#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct {
    int (*create)();
} ShapeFactory;

typedef struct {
    void (*draw)();
} Shape;

Shape* Circle() {
    Shape* circle = (Shape*)malloc(sizeof(Shape));
    circle->draw = (void (*)())printf("Drawing Circle\n");
    return circle;
}

Shape* Square() {
    Shape* square = (Shape*)malloc(sizeof(Shape));
    square->draw = (void (*)())printf("Drawing Square\n");
    return square;
}

ShapeFactory circleFactory = {Circle};
ShapeFactory squareFactory = {Square};

Shape* createShape(char type) {
    if (type == 'C') {
        return circleFactory.create();
    } else if (type == 'S') {
        return squareFactory.create();
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    char shapeType = rand() % 2 == 0 ? 'C' : 'S';
    Shape* shape = createShape(shapeType);
    if (shape) {
        shape->draw();
        free(shape);
    }
    return 0;
}