#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Design Pattern
typedef enum {
    TYPE_A,
    TYPE_B
} ShapeType;

typedef struct Shape {
    virtual void draw() = 0;
} Shape;

typedef struct Circle {
    void draw() {
        printf("Drawing Circle\n");
    }
} Circle;

typedef struct Square {
    void draw() {
        printf("Drawing Square\n");
    }
} Square;

Shape* createShape(ShapeType type) {
    if (type == TYPE_A) {
        return (Shape*)malloc(sizeof(Circle));
    } else {
        return (Shape*)malloc(sizeof(Square));
    }
}

int main() {
    srand(time(NULL));

    ShapeType shapeType = (ShapeType)(rand() % 2);
    Shape* shape = createShape(shapeType);
    shape->draw();

    Singleton* instance = getInstance();
    instance->value = 42;
    printf("Singleton value: %d\n", instance->value);

    free(shape);

    return 0;
}