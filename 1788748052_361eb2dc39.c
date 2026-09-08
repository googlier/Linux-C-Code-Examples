#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE (Singleton::getInstance())
class Singleton {
private:
    static Singleton* instance;
    Singleton() {}
public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
    void operation() {
        printf("Singleton operation\n");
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
class ShapeFactory {
public:
    static Shape* createShape(ShapeType type) {
        switch(type) {
            case CIRCLE: return new Circle();
            case SQUARE: return new Square();
            default: return NULL;
        }
    }
};

int main() {
    srand(time(0));
    ShapeType type = static_cast<ShapeType>(rand() % 2);
    Shape* shape = ShapeFactory::createShape(type);
    shape->draw();
    INSTANCE->operation();
    delete shape;
    return 0;
}