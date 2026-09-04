#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL
#define GET_INSTANCE if (instance == NULL) instance = new Singleton();
#define DELETE_INSTANCE delete instance; instance = NULL

class Singleton {
private:
    Singleton() {}
    ~Singleton() {}
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;

public:
    static Singleton* getInstance() {
        GET_INSTANCE
        return instance;
    }

    void doSomething() {
        printf("Singleton is doing something\n");
    }
};

// Factory Pattern
class Shape {
public:
    virtual void draw() = 0;
    virtual ~Shape() {}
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
    static Shape* getShape(const std::string& shapeType) {
        if (shapeType == "CIRCLE") {
            return new Circle();
        } else if (shapeType == "SQUARE") {
            return new Square();
        }
        return nullptr;
    }
};

int main() {
    srand(time(0));

    // Singleton Usage
    Singleton::getInstance()->doSomething();

    // Factory Usage
    std::string shapeType = rand() % 2 == 0 ? "CIRCLE" : "SQUARE";
    Shape* shape = ShapeFactory::getShape(shapeType);
    if (shape) {
        shape->draw();
        delete shape;
    }

    return 0;
}