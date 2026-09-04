#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL
#define GET_INSTANCE Singleton* getInstance() { \
    if (instance == NULL) { \
        instance = new Singleton(); \
    } \
    return instance; \
}

class Singleton {
private:
    Singleton() {}
    ~Singleton() {}
    SINGLETON_INSTANCE;
public:
    GET_INSTANCE;
    void showMessage() {
        printf("Singleton Pattern\n");
    }
};

// Factory Method Design Pattern
class Shape {
public:
    virtual void draw() = 0;
    virtual ~Shape() {}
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
    Shape* getShape(const std::string& shapeType) {
        if (shapeType == "CIRCLE") {
            return new Circle();
        } else if (shapeType == "SQUARE") {
            return new Square();
        }
        return NULL;
    }
};

int main() {
    srand(time(0));

    ShapeFactory* factory = new ShapeFactory();
    Shape* shape = factory->getShape(rand() % 2 == 0 ? "CIRCLE" : "SQUARE");
    shape->draw();

    delete shape;
    delete factory;

    Singleton* singleton = Singleton::getInstance();
    singleton->showMessage();

    return 0;
}