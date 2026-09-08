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
typedef enum {
    TYPE_A,
    TYPE_B
} ShapeType;

typedef struct {
    void (*draw)();
} Shape;

Shape* createShape(ShapeType type) {
    switch (type) {
        case TYPE_A:
            return (Shape*)malloc(sizeof(Shape) + sizeof(int));
        case TYPE_B:
            return (Shape*)malloc(sizeof(Shape) + sizeof(double));
        default:
            return NULL;
    }
}

void drawShapeA(void* shape) {
    ((int*)((Shape*)shape + 1))->value = 10;
    printf("Drawing shape A with value: %d\n", ((int*)((Shape*)shape + 1))->value);
}

void drawShapeB(void* shape) {
    ((double*)((Shape*)shape + 1))->value = 3.14;
    printf("Drawing shape B with value: %f\n", ((double*)((Shape*)shape + 1))->value);
}

int main() {
    srand(time(NULL));

    ShapeType type = (ShapeType)(rand() % 2);
    Shape* shape = createShape(type);

    if (shape) {
        switch (type) {
            case TYPE_A:
                ((Shape*)shape)->draw = drawShapeA;
                break;
            case TYPE_B:
                ((Shape*)shape)->draw = drawShapeB;
                break;
        }
        ((Shape*)shape)->draw(shape);
        free(shape);
    }

    Singleton* instance = getInstance();
    instance->value = 42;
    printf("Singleton value: %d\n", instance->value);

    return 0;
}