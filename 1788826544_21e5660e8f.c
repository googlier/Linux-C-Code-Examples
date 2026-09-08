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

Shape* createShape(char shapeType) {
    Shape* shape = (Shape*)malloc(sizeof(Shape));
    if (shapeType == 'C') {
        shape->draw = drawCircle;
    } else if (shapeType == 'S') {
        shape->draw = drawSquare;
    }
    return shape;
}

int main() {
    srand(time(0));
    char shapeType = (rand() % 2 == 0) ? 'C' : 'S';
    Shape* shape = createShape(shapeType);
    shape->draw();
    free(shape);
    return 0;
}