#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing a Circle\n");
}

void drawSquare(void) {
    printf("Drawing a Square\n");
}

Shape* createShape(char type) {
    Shape* shape;
    if (type == 'C') {
        shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
    } else if (type == 'S') {
        shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawSquare;
    }
    return shape;
}

int main() {
    srand(time(0));
    char type = (rand() % 2) ? 'C' : 'S';
    Shape* shape = createShape(type);
    shape->draw();
    free(shape);
    return 0;
}