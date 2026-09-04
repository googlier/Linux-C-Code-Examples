#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Factory Design Pattern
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
    if (strcmp(shapeType, "Circle") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
        return shape;
    } else if (strcmp(shapeType, "Square") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawSquare;
        return shape;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    char shapes[10][10] = {"Circle", "Square"};
    int randomIndex = rand() % 2;
    Shape* shape = createShape(shapes[randomIndex]);
    shape->draw();
    free(shape);
    return 0;
}