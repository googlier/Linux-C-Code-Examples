#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonInstance static Instance* instance = NULL; \
                        if (instance == NULL) { \
                            instance = new Instance(); \
                        } \
                        return instance;

class Singleton {
public:
    Singleton() {}
    SingletonInstance
    ~Singleton() {}
    void print() {
        printf("Singleton instance\n");
    }
};

// Factory Design Pattern
class Shape {
public:
    virtual void draw() = 0;
};

class Circle : public Shape {
public:
    void draw() {
        printf("Drawing a Circle\n");
    }
};

class Square : public Shape {
public:
    void draw() {
        printf("Drawing a Square\n");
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
        return NULL;
    }
};

int main() {
    srand(time(NULL));

    Singleton* singleton = Singleton::getInstance();
    singleton->print();

    Shape* shape = ShapeFactory::getShape("CIRCLE");
    shape->draw();

    shape = ShapeFactory::getShape("SQUARE");
    shape->draw();

    delete shape;
    delete shape;

    return 0;
}