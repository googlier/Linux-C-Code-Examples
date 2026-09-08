#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing a circle\n");
}

void drawRectangle(void) {
    printf("Drawing a rectangle\n");
}

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (strcmp(shapeType, "rectangle") == 0) {
        Shape* rectangle = (Shape*)malloc(sizeof(Shape));
        rectangle->draw = drawRectangle;
        return rectangle;
    }
    return NULL;
}

int main(void) {
    srand(time(0));
    char* shapeType[] = {"circle", "rectangle"};
    int randomIndex = rand() % 2;

    Shape* shape = createShape(shapeType[randomIndex]);
    if (shape != NULL) {
        shape->draw();
        free(shape);
    } else {
        printf("Invalid shape type\n");
    }

    return 0;
}