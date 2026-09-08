#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Method Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (strcmp(shapeType, "square") == 0) {
        Shape* square = (Shape*)malloc(sizeof(Shape));
        square->draw = drawSquare;
        return square;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(0));
    char* shapes[2] = {"circle", "square"};
    int index = rand() % 2;
    Shape* shape = createShape(shapes[index]);
    if (shape != NULL) {
        shape->draw();
        free(shape);
    } else {
        printf("Invalid shape type\n");
    }
    return 0;
}