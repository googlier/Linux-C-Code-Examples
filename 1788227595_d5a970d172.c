#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    static struct Singleton* instance;
    int data;
    struct Singleton() {
        data = rand() % 100;
    }
    static struct Singleton* getInstance() {
        if (instance == NULL) {
            instance = new struct Singleton();
        }
        return instance;
    }
};
struct Singleton* Singleton::instance = NULL;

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
    static Shape* createShape(ShapeType shapeType) {
        switch (shapeType) {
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
    Shape* shape = ShapeFactory::createShape((ShapeType)(rand() % 2));
    shape->draw();
    Singleton* singleton = Singleton::getInstance();
    printf("Singleton Data: %d\n", singleton->data);
    delete shape;
    delete singleton;
    return 0;
}