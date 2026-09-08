#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory pattern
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
    if (strcmp(shapeType, "circle") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
        return shape;
    } else if (strcmp(shapeType, "square") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawSquare;
        return shape;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    char* shapes[] = {"circle", "square"};
    Shape* myShape = ShapeFactory(shapes[rand() % 2]);
    if (myShape != NULL) {
        myShape->draw();
        free(myShape);
    }
    return 0;
}