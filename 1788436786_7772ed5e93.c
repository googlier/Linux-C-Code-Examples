#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Pattern
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

void drawCircle() {
    printf("Drawing a Circle\n");
}

void drawSquare() {
    printf("Drawing a Square\n");
}

Shape* createCircle() {
    Shape* circle = (Shape*)malloc(sizeof(Shape));
    circle->draw = drawCircle;
    return circle;
}

Shape* createSquare() {
    Shape* square = (Shape*)malloc(sizeof(Shape));
    square->draw = drawSquare;
    return square;
}

// Strategy Pattern
typedef struct DrawingStrategy {
    void (*draw)(Shape*);
} DrawingStrategy;

void drawUsingCircle(Shape* shape) {
    printf("Drawing using Circle strategy\n");
    shape->draw();
}

void drawUsingSquare(Shape* shape) {
    printf("Drawing using Square strategy\n");
    shape->draw();
}

// Main function
int main() {
    srand(time(NULL));

    Shape* shapes[2];
    DrawingStrategy* strategies[2];

    // Randomly create a circle or square
    if (rand() % 2 == 0) {
        shapes[0] = createCircle();
    } else {
        shapes[0] = createSquare();
    }

    // Randomly select a drawing strategy
    if (rand() % 2 == 0) {
        strategies[0] = drawUsingCircle;
    } else {
        strategies[0] = drawUsingSquare;
    }

    // Draw the shape using the selected strategy
    strategies[0](shapes[0]);

    // Clean up
    free(shapes[0]);

    return 0;
}