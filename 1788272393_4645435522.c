#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory pattern implementation
enum ShapeType { CIRCLE, SQUARE };

typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(enum ShapeType type) {
    Shape* shape = (Shape*)malloc(sizeof(Shape));
    if (type == CIRCLE) {
        shape->draw = drawCircle;
    } else if (type == SQUARE) {
        shape->draw = drawSquare;
    }
    return shape;
}

int main() {
    srand(time(0));
    enum ShapeType type = rand() % 2 == 0 ? CIRCLE : SQUARE;
    Shape* shape = createShape(type);
    shape->draw();
    free(shape);
    return 0;
}