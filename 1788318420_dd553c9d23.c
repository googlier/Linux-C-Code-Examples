#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Pattern
typedef struct {
    void (*create)(int);
} ShapeFactory;

typedef struct {
    void draw;
} Shape;

void drawCircle(int size) {
    printf("Drawing Circle of size %d\n", size);
}

void drawSquare(int size) {
    printf("Drawing Square of size %d\n", size);
}

Shape* createCircle(int size) {
    Shape* circle = (Shape*)malloc(sizeof(Shape));
    circle->draw = drawCircle;
    return circle;
}

Shape* createSquare(int size) {
    Shape* square = (Shape*)malloc(sizeof(Shape));
    square->draw = drawSquare;
    return square;
}

ShapeFactory factory = {
    .create = createCircle
};

int main() {
    srand(time(0));
    int shapeType = rand() % 2;

    if (shapeType == 0) {
        factory.create = createCircle;
    } else {
        factory.create = createSquare;
    }

    int size = rand() % 10 + 1;
    Shape* shape = factory.create(size);
    shape->draw(size);

    free(shape);

    Singleton* instance = getInstance();
    instance->value = 42;

    printf("Singleton Value: %d\n", instance->value);

    return 0;
}