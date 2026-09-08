#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Pattern
typedef enum ShapeType {
    CIRCLE,
    RECTANGLE
} ShapeType;

typedef struct Shape {
    ShapeType type;
    void (*draw)();
} Shape;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawRectangle() {
    printf("Drawing Rectangle\n");
}

Shape* createShape(ShapeType type) {
    Shape* shape = (Shape*)malloc(sizeof(Shape));
    shape->type = type;
    if (type == CIRCLE) {
        shape->draw = drawCircle;
    } else if (type == RECTANGLE) {
        shape->draw = drawRectangle;
    }
    return shape;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    ShapeType shapeType = rand() % 2 == 0 ? CIRCLE : RECTANGLE;
    Shape* shape = createShape(shapeType);
    printf("Created Shape Type: ");
    if (shape->type == CIRCLE) {
        printf("Circle\n");
    } else {
        printf("Rectangle\n");
    }
    shape->draw();

    free(singleton);
    free(shape);

    return 0;
}