#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static Singleton* instance;
    Singleton(int value) : data(value) {}
};

Singleton* Singleton::instance = nullptr;

Singleton* getInstance(int value) {
    if (instance == nullptr) {
        instance = new Singleton(value);
    }
    return instance;
}

// Factory Design Pattern
enum ShapeType {
    CIRCLE,
    SQUARE
};

class Shape {
public:
    virtual void draw() = 0;
};

class Circle : public Shape {
public:
    void draw() override {
        printf("Drawing a circle\n");
    }
};

class Square : public Shape {
public:
    void draw() override {
        printf("Drawing a square\n");
    }
};

class ShapeFactory {
public:
    static Shape* createShape(ShapeType type) {
        switch (type) {
            case CIRCLE:
                return new Circle();
            case SQUARE:
                return new Square();
            default:
                return nullptr;
        }
    }
};

int main() {
    srand(time(0));

    // Use Singleton
    int value = rand() % 100;
    Singleton* singletonInstance = getInstance(value);
    printf("Singleton data: %d\n", singletonInstance->data);

    // Use Factory
    ShapeType shapeType = (ShapeType)(rand() % 2);
    Shape* shape = ShapeFactory::createShape(shapeType);
    if (shape) {
        shape->draw();
        delete shape;
    }

    return 0;
}