#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int value;
};

struct Singleton* getSingletonInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
enum ShapeType { CIRCLE, RECTANGLE };

struct Shape {
    virtual void draw() = 0;
};

struct Circle : public Shape {
    void draw() {
        printf("Drawing Circle\n");
    }
};

struct Rectangle : public Shape {
    void draw() {
        printf("Drawing Rectangle\n");
    }
};

struct ShapeFactory {
    static Shape* createShape(enum ShapeType type) {
        switch(type) {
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
    
    // Use Singleton
    struct Singleton* singleton = getSingletonInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Use Factory
    enum ShapeType shapeType = (enum ShapeType)(rand() % 2);
    struct Shape* shape = ShapeFactory::createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        delete shape;
    }

    return 0;
}