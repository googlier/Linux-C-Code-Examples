#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Factory pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing a circle\n");
}

void drawSquare(void) {
    printf("Drawing a square\n");
}

Shape* ShapeFactory(char shapeType) {
    if (shapeType == 'c') {
        return (Shape*)malloc(sizeof(Shape));
    } else if (shapeType == 's') {
        return (Shape*)malloc(sizeof(Shape));
    } else {
        return NULL;
    }
}

// Strategy pattern
typedef struct DrawingStrategy {
    void (*draw)(Shape*);
} DrawingStrategy;

void drawCircleStrategy(Shape* shape) {
    shape->draw();
}

void drawSquareStrategy(Shape* shape) {
    shape->draw();
}

DrawingStrategy* DrawingStrategyFactory(char strategyType) {
    if (strategyType == 'c') {
        DrawingStrategy* strategy = (DrawingStrategy*)malloc(sizeof(DrawingStrategy));
        strategy->draw = drawCircleStrategy;
        return strategy;
    } else if (strategyType == 's') {
        DrawingStrategy* strategy = (DrawingStrategy*)malloc(sizeof(DrawingStrategy));
        strategy->draw = drawSquareStrategy;
        return strategy;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));

    Shape* shapes[ARRAY_SIZE];
    DrawingStrategy* strategies[ARRAY_SIZE];

    for (int i = 0; i < ARRAY_SIZE; i++) {
        char shapeType = (rand() % 2 == 0) ? 'c' : 's';
        shapes[i] = ShapeFactory(shapeType);

        if (shapeType == 'c') {
            shapes[i]->draw = drawCircle;
        } else {
            shapes[i]->draw = drawSquare;
        }

        char strategyType = (rand() % 2 == 0) ? 'c' : 's';
        strategies[i] = DrawingStrategyFactory(strategyType);
    }

    for (int i = 0; i < ARRAY_SIZE; i++) {
        strategies[i]->draw(shapes[i]);
    }

    for (int i = 0; i < ARRAY_SIZE; i++) {
        free(shapes[i]);
        free(strategies[i]);
    }

    return 0;
}