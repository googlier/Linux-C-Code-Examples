#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        instance->data = rand() % 100;
    }
    return instance;
}

void destroyInstance() {
    free(instance);
    instance = NULL;
}

// Factory Design Pattern
enum ShapeType {
    CIRCLE,
    SQUARE
};

struct Shape {
    virtual void draw() = 0;
};

struct Circle : public Shape {
    void draw() {
        printf("Drawing Circle\n");
    }
};

struct Square : public Shape {
    void draw() {
        printf("Drawing Square\n");
    }
};

struct ShapeFactory {
    static Shape* getShape(enum ShapeType type) {
        switch (type) {
            case CIRCLE:
                return new Circle();
            case SQUARE:
                return new Square();
            default:
                fprintf(stderr, "Unknown shape type\n");
                exit(1);
        }
    }
};

int main() {
    srand(time(NULL));

    // Singleton Example
    struct Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);
    destroyInstance();

    // Factory Example
    enum ShapeType shapeType = (enum ShapeType)(rand() % 2);
    struct Shape *shape = ShapeFactory::getShape(shapeType);
    shape->draw();
    delete shape;

    return 0;
}