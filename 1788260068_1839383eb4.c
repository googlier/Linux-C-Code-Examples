#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing a Circle\n");
}

void drawRectangle(void) {
    printf("Drawing a Rectangle\n");
}

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
        return shape;
    } else if (strcmp(shapeType, "rectangle") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawRectangle;
        return shape;
    }
    return NULL;
}

int main() {
    srand(time(0));
    char* shapes[] = {"circle", "rectangle"};
    Shape* shape = createShape(shapes[rand() % 2]);
    shape->draw();
    free(shape);
    return 0;
}