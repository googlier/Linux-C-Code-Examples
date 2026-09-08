#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Pattern
typedef struct {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* ShapeFactory(char type) {
    if (type == 'C') {
        return (Shape*)malloc(sizeof(Shape));
        ((Shape*)malloc(sizeof(Shape)))->draw = drawCircle;
    } else if (type == 'S') {
        return (Shape*)malloc(sizeof(Shape));
        ((Shape*)malloc(sizeof(Shape)))->draw = drawSquare;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    char shapeType = rand() % 2 == 0 ? 'C' : 'S';
    Shape* shape = ShapeFactory(shapeType);
    if (shape) {
        shape->draw();
        free(shape);
    }
    return 0;
}