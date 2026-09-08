#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton::getInstance()

class Singleton {
private:
    static Singleton* instance;
    Singleton() {}
public:
    static Singleton* getInstance() {
        if (instance == nullptr) {
            instance = new Singleton();
        }
        return instance;
    }
    void doSomething() {
        printf("Doing something...\n");
    }
};

// Factory Design Pattern
enum ShapeType { CIRCLE, SQUARE };

class Shape {
public:
    virtual void draw() = 0;
    virtual ~Shape() {}
};

class Circle : public Shape {
public:
    void draw() override {
        printf("Drawing Circle\n");
    }
};

class Square : public Shape {
public:
    void draw() override {
        printf("Drawing Square\n");
    }
};

Shape* createShape(ShapeType type) {
    switch (type) {
        case CIRCLE:
            return new Circle();
        case SQUARE:
            return new Square();
        default:
            return nullptr;
    }
}

int main() {
    srand(time(0));
    ShapeType shapeType = (ShapeType)(rand() % 2);
    Shape* shape = createShape(shapeType);
    if (shape != nullptr) {
        shape->draw();
        delete shape;
    }
    INSTANCE->doSomething();
    return 0;
}