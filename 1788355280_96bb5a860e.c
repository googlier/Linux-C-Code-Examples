#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef enum {
    TYPE_A,
    TYPE_B
} ShapeType;

typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

void drawA(struct Shape* shape) {
    printf("Drawing A\n");
}

void drawB(struct Shape* shape) {
    printf("Drawing B\n");
}

Shape* createShape(ShapeType type) {
    Shape* shape;
    switch (type) {
        case TYPE_A:
            shape = (Shape*)malloc(sizeof(Shape));
            shape->draw = drawA;
            break;
        case TYPE_B:
            shape = (Shape*)malloc(sizeof(Shape));
            shape->draw = drawB;
            break;
    }
    return shape;
}

int main() {
    srand(time(NULL));

    // Using Singleton
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Using Factory
    ShapeType type = rand() % 2;
    Shape* shape = createShape(type);
    shape->draw(shape);

    return 0;
}