#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory design pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing a circle\n");
}

void drawSquare(void) {
    printf("Drawing a square\n");
}

Shape* createShape(char type) {
    if (type == 'C') {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
        return shape;
    } else if (type == 'S') {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawSquare;
        return shape;
    }
    return NULL;
}

int main() {
    srand(time(0));
    char type = 'C' + rand() % 2;
    Shape* shape = createShape(type);
    shape->draw();
    free(shape);
    return 0;
}