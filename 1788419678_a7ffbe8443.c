#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory design pattern implementation
typedef struct {
    void (*draw)();
} Shape;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* ShapeFactory(char* shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (strcmp(shapeType, "square") == 0) {
        Shape* square = (Shape*)malloc(sizeof(Shape));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    char shapeTypes[5][10] = {"circle", "square", "circle", "square", "circle"};
    for (int i = 0; i < 5; i++) {
        Shape* shape = ShapeFactory(shapeTypes[i]);
        if (shape != NULL) {
            shape->draw();
            free(shape);
        }
    }
    return 0;
}