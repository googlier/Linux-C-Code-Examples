#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
    Singleton() : data(rand() % 100) {}
    static struct Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
};
struct Singleton* Singleton::instance = NULL;

// Factory Design Pattern
enum ShapeType { CIRCLE, SQUARE };
struct Shape {
    virtual void draw() = 0;
    virtual ~Shape() {}
};
struct Circle : public Shape {
    void draw() override { printf("Drawing Circle\n"); }
};
struct Square : public Shape {
    void draw() override { printf("Drawing Square\n"); }
};
struct ShapeFactory {
    static Shape* createShape(ShapeType type) {
        switch (type) {
            case CIRCLE: return new Circle();
            case SQUARE: return new Square();
            default: return NULL;
        }
    }
};

int main() {
    srand(time(NULL));
    Singleton* singleton = Singleton::getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    ShapeType shapeType = (ShapeType)(rand() % 2);
    Shape* shape = ShapeFactory::createShape(shapeType);
    if (shape) {
        shape->draw();
        delete shape;
    }

    return 0;
}