#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing a Circle\n");
}

void drawSquare(void) {
    printf("Drawing a Square\n");
}

Shape* shapeFactory(char type) {
    Shape* shape = (Shape*)malloc(sizeof(Shape));
    if (type == 'c') {
        shape->draw = drawCircle;
    } else if (type == 's') {
        shape->draw = drawSquare;
    }
    return shape;
}

int main() {
    srand(time(0));
    char shapeType = (rand() % 2 == 0) ? 'c' : 's';

    Shape* shape = shapeFactory(shapeType);
    shape->draw();

    free(shape);
    return 0;
}