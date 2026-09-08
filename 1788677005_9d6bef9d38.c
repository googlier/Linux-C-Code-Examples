#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawRectangle(void) {
    printf("Drawing Rectangle\n");
}

Shape* createShape(int type) {
    if (type == 0) {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (type == 1) {
        Shape* rectangle = (Shape*)malloc(sizeof(Shape));
        rectangle->draw = drawRectangle;
        return rectangle;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int shapeType = rand() % 2;

    Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    return 0;
}