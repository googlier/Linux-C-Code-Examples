#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL;

class Singleton {
private:
    Singleton() {}
    ~Singleton() {}
    Singleton(const Singleton&) {}
    Singleton& operator=(const Singleton&) {}

public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }

    void doSomething() {
        printf("Singleton instance is doing something\n");
    }
};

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
    static Shape* createShape(const char* shapeType) {
        if (strcmp(shapeType, "circle") == 0) {
            return new Circle();
        } else if (strcmp(shapeType, "square") == 0) {
            return new Square();
        }
        return NULL;
    }
};

int main() {
    srand(time(NULL));

    // Using Singleton Pattern
    Singleton* singletonInstance = Singleton::getInstance();
    singletonInstance->doSomething();

    // Using Factory Pattern
    const char* shapeType = (rand() % 2 == 0) ? "circle" : "square";
    Shape* shape = ShapeFactory::createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        delete shape;
    }

    return 0;
}