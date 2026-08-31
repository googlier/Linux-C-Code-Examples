#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;
struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;  // Initialize with a random value
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Factory Design Pattern
enum ShapeType {
    SHAPE_CIRCLE,
    SHAPE_RECTANGLE
};

struct Shape {
    virtual void draw() = 0;
};

struct Circle : public Shape {
    void draw() override {
        printf("Drawing a Circle\n");
    }
};

struct Rectangle : public Shape {
    void draw() override {
        printf("Drawing a Rectangle\n");
    }
};

struct ShapeFactory {
    static Shape* createShape(enum ShapeType type) {
        switch(type) {
            case SHAPE_CIRCLE:
                return new Circle();
            case SHAPE_RECTANGLE:
                return new Rectangle();
            default:
                return NULL;
        }
    }
};

int main() {
    srand(time(NULL));  // Seed for random number generation

    struct Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);
    freeInstance();

    enum ShapeType shapeType = (enum ShapeType)(rand() % 2);
    struct Shape* shape = ShapeFactory::createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        delete shape;
    }

    return 0;
}