#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory pattern
typedef struct {
    void (*draw)(void);
} Shape;

typedef struct {
    Shape base;
    void (*draw)(void);
} Circle;

typedef struct {
    Shape base;
    void (*draw)(void);
} Square;

Circle* create_circle() {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->base.draw = (void (*)())circle_draw;
    return circle;
}

Square* create_square() {
    Square* square = (Square*)malloc(sizeof(Square));
    square->base.draw = (void (*)())square_draw;
    return square;
}

void circle_draw() {
    printf("Drawing a circle\n");
}

void square_draw() {
    printf("Drawing a square\n");
}

int main() {
    srand(time(0));
    Shape* shapes[10];
    for (int i = 0; i < 10; i++) {
        if (rand() % 2 == 0) {
            shapes[i] = (Shape*)create_circle();
        } else {
            shapes[i] = (Shape*)create_square();
        }
        shapes[i]->draw();
    }
    for (int i = 0; i < 10; i++) {
        free(shapes[i]);
    }
    return 0;
}