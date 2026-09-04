#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory design pattern
typedef struct {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(char type) {
    Shape* shape;
    if (type == 'C') {
        shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
    } else if (type == 'S') {
        shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawSquare;
    } else {
        shape = NULL;
    }
    return shape;
}

int main() {
    srand(time(NULL));
    char shapeType = (rand() % 2) ? 'C' : 'S';
    Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }
    return 0;
}