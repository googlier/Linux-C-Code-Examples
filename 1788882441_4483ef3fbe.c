#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    struct Singleton* instance;
};

struct Singleton* getInstance() {
    static struct Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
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
    static Shape* createShape(enum ShapeType type) {
        switch (type) {
            case CIRCLE:
                return new Circle();
            case SQUARE:
                return new Square();
            default:
                return NULL;
        }
    }
};

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    struct Singleton* singleton = getInstance();
    singleton->data = rand() % 100;
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Method Pattern Usage
    enum ShapeType shapeType = (enum ShapeType)(rand() % 2);
    Shape* shape = ShapeFactory::createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        delete shape;
    }

    return 0;
}