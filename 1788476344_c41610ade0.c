#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct {
    void (*draw)();
} Shape;

typedef struct {
    Shape shape;
} Circle;

typedef struct {
    Shape shape;
} Square;

void drawCircle() {
    printf("Drawing a Circle\n");
}

void drawSquare() {
    printf("Drawing a Square\n");
}

Circle* createCircle() {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->shape.draw = drawCircle;
    return circle;
}

Square* createSquare() {
    Square* square = (Square*)malloc(sizeof(Square));
    square->shape.draw = drawSquare;
    return square;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)();
} Strategy;

typedef struct {
    Strategy strategy;
} Context;

void executeDrawCircle() {
    printf("Executing drawCircle strategy\n");
}

void executeDrawSquare() {
    printf("Executing drawSquare strategy\n");
}

void setStrategy(Context* context, Strategy strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->strategy.execute();
}

int main() {
    srand(time(0));
    int shapeType = rand() % 2;

    Shape* shape;
    if (shapeType == 0) {
        shape = ((Shape*)createCircle());
    } else {
        shape = ((Shape*)createSquare());
    }

    Context context;
    if (shapeType == 0) {
        setStrategy(&context, (Strategy){executeDrawCircle});
    } else {
        setStrategy(&context, (Strategy){executeDrawSquare});
    }

    shape->draw();
    executeStrategy(&context);

    free(shape);

    return 0;
}