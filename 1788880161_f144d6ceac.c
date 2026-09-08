#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    struct Singleton* instance;
};

struct Singleton* getInstance() {
    static struct Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
enum ShapeType {
    CIRCLE,
    RECTANGLE
};

struct Shape {
    void (*draw)(struct Shape*);
};

void drawCircle(struct Shape* shape) {
    printf("Drawing Circle\n");
}

void drawRectangle(struct Shape* shape) {
    printf("Drawing Rectangle\n");
}

struct Shape* createShape(enum ShapeType type) {
    struct Shape* shape;
    switch(type) {
        case CIRCLE:
            shape = (struct Shape*)malloc(sizeof(struct Shape));
            shape->draw = drawCircle;
            break;
        case RECTANGLE:
            shape = (struct Shape*)malloc(sizeof(struct Shape));
            shape->draw = drawRectangle;
            break;
        default:
            return NULL;
    }
    return shape;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    struct Singleton* singleton1 = getInstance();
    struct Singleton* singleton2 = getInstance();
    printf("Singleton Value: %d\n", singleton1->value);
    printf("Singleton Addresses: %p, %p\n", singleton1, singleton2);

    // Factory Pattern Usage
    enum ShapeType shapeType = rand() % 2;
    struct Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw(shape);
        free(shape);
    } else {
        printf("Invalid Shape Type\n");
    }

    return 0;
}