#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int init = 0;
    if (init == 0) {
        instance.data = rand() % 100;
        init = 1;
    }
    return &instance;
}

// Factory design pattern
typedef enum {
    TYPE_A,
    TYPE_B
} ShapeType;

typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

void drawCircle(struct Shape* shape) {
    printf("Drawing Circle\n");
}

void drawSquare(struct Shape* shape) {
    printf("Drawing Square\n");
}

Shape* createShape(ShapeType type) {
    if (type == TYPE_A) {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (type == TYPE_B) {
        Shape* square = (Shape*)malloc(sizeof(Shape));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton pattern usage
    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    // Factory pattern usage
    ShapeType shapeType = rand() % 2;
    Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw(shape);
        free(shape);
    }

    return 0;
}