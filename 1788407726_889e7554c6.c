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
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
enum ShapeType {CIRCLE, RECTANGLE};

struct Shape {
    enum ShapeType type;
    virtual void draw() = 0;
};

struct Circle : Shape {
    void draw() {
        printf("Drawing Circle\n");
    }
};

struct Rectangle : Shape {
    void draw() {
        printf("Drawing Rectangle\n");
    }
};

struct ShapeFactory {
    static Shape* createShape(enum ShapeType type) {
        switch (type) {
            case CIRCLE:
                return new Circle();
            case RECTANGLE:
                return new Rectangle();
            default:
                return NULL;
        }
    }
};

int main() {
    srand(time(NULL));
    struct Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    enum ShapeType shapeType = (enum ShapeType)(rand() % 2);
    Shape *shape = ShapeFactory::createShape(shapeType);
    shape->draw();

    free(singleton);
    free(shape);

    return 0;
}