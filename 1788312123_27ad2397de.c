#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
    Singleton(int val) : data(val) {}
    static struct Singleton* getInstance(int val) {
        if (instance == NULL) {
            instance = new Singleton(val);
        }
        return instance;
    }
};
struct Singleton* Singleton::instance = NULL;

// Factory Method Design Pattern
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
    srand(time(NULL));

    // Singleton Usage
    Singleton* singleton = Singleton::getInstance(10);
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Method Usage
    ShapeType shapeType = static_cast<ShapeType>(rand() % 2);
    Shape* shape = ShapeFactory::createShape(shapeType);
    if (shape) {
        shape->draw();
        delete shape;
    }

    return 0;
}