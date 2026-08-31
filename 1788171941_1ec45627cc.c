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

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* ShapeFactory(char* shapeType) {
    if (shapeType == NULL) {
        return NULL;
    }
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
    char* shapes[] = {"circle", "square"};
    int shapeIndex = rand() % 2;
    Shape* shape = ShapeFactory(shapes[shapeIndex]);
    if (shape != NULL) {
        shape->draw();
        free(shape);
    } else {
        printf("Invalid shape type\n");
    }
    return 0;
}