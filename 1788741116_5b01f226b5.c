#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct {
    void (*create)();
} Factory;

typedef struct {
    void (*draw)();
} Shape;

Shape* createCircle() {
    Shape* circle = (Shape*)malloc(sizeof(Shape));
    circle->draw = (void (*)())printf("Drawing a Circle\n");
    return circle;
}

Shape* createSquare() {
    Shape* square = (Shape*)malloc(sizeof(Shape));
    square->draw = (void (*)())printf("Drawing a Square\n");
    return square;
}

Factory circleFactory = {createCircle};
Factory squareFactory = {createSquare};

Factory* chooseFactory(int shape) {
    if (shape == 1) return &circleFactory;
    else return &squareFactory;
}

int main() {
    srand(time(0));
    int shape = rand() % 2 + 1;
    Factory* factory = chooseFactory(shape);
    Shape* shapeObj = factory->create();
    shapeObj->draw();
    free(shapeObj);
    return 0;
}