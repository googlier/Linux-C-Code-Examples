#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    static struct Singleton* instance;
    int data;

    Singleton(int val) : data(val) {}

    static struct Singleton* getInstance(int val) {
        if (instance == NULL) {
            instance = new Singleton(val);
        }
        return instance;
    }
};

struct Singleton* Singleton::instance = NULL;

// Factory Design Pattern
enum ShapeType { CIRCLE, SQUARE };

class Shape {
public:
    virtual void draw() = 0;
};

class Circle : public Shape {
public:
    void draw() {
        printf("Drawing Circle\n");
    }
};

class Square : public Shape {
public:
    void draw() {
        printf("Drawing Square\n");
    }
};

class ShapeFactory {
public:
    static Shape* createShape(ShapeType type) {
        switch(type) {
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
    ShapeType shapeType = (ShapeType)(rand() % 2);

    Shape* shape = ShapeFactory::createShape(shapeType);
    shape->draw();

    Singleton* singletonInstance = Singleton::getInstance(rand() % 100);
    printf("Singleton Data: %d\n", singletonInstance->data);

    return 0;
}