#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing a circle\n");
}

void drawSquare(void) {
    printf("Drawing a square\n");
}

Shape* ShapeFactory(char* shapeType) {
    if (shapeType == NULL) {
        return NULL;
    }
    if (strcmp(shapeType, "CIRCLE") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
        return shape;
    } else if (strcmp(shapeType, "SQUARE") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawSquare;
        return shape;
    }
    return NULL;
}

int main() {
    srand(time(0));
    char* shapeType = (rand() % 2 == 0) ? "CIRCLE" : "SQUARE";
    Shape* shape = ShapeFactory(shapeType);
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }
    return 0;
}