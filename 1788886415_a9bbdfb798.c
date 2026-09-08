#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonClass static Singleton* getInstance()

class Singleton {
private:
    static Singleton* instance;

    // Private Constructor
    Singleton() {}

public:
    // Delete copy constructor and assignment operator
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;

    // Method to access instance
    SingletonClass {
        if (instance == nullptr) {
            instance = new Singleton();
        }
        return instance;
    }

    // Method to perform some operation
    void doSomething() {
        printf("Singleton instance is doing something\n");
    }
};

Singleton* Singleton::instance = nullptr;

// Factory Design Pattern
class Shape {
public:
    virtual void draw() = 0;
    virtual ~Shape() {}
};

class Circle : public Shape {
public:
    void draw() override {
        printf("Drawing a Circle\n");
    }
};

class Square : public Shape {
public:
    void draw() override {
        printf("Drawing a Square\n");
    }
};

class ShapeFactory {
public:
    static Shape* createShape(int type) {
        if (type == 1) {
            return new Circle();
        } else if (type == 2) {
            return new Square();
        }
        return nullptr;
    }
};

int main() {
    srand(time(0));
    int shapeType = rand() % 2 + 1;

    Shape* shape = ShapeFactory::createShape(shapeType);
    shape->draw();

    Singleton* singleton = Singleton::getInstance();
    singleton->doSomething();

    delete shape;

    return 0;
}