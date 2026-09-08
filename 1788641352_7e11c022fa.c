#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Factory Pattern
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
    Shape* shape = (Shape*)malloc(sizeof(Shape));
    if (type == 'C') {
        shape->draw = drawCircle;
    } else if (type == 'S') {
        shape->draw = drawSquare;
    }
    return shape;
}

int main() {
    srand(time(0));
    char types[SIZE] = {'C', 'S', 'C', 'S', 'C', 'S', 'C', 'S', 'C', 'S'};
    Shape* shapes[SIZE];

    for (int i = 0; i < SIZE; i++) {
        shapes[i] = createShape(types[i]);
    }

    for (int i = 0; i < SIZE; i++) {
        shapes[i]->draw();
        free(shapes[i]);
    }

    return 0;
}