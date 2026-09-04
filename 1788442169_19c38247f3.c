#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Pattern
typedef struct {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(int type) {
    Shape* shape;
    if (type == 0) {
        shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
    } else {
        shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawSquare;
    }
    return shape;
}

int main(void) {
    srand(time(NULL));
    int shapeType = rand() % 2;
    Shape* shape = createShape(shapeType);
    shape->draw();
    free(shape);
    return 0;
}