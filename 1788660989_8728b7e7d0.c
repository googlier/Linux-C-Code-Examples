#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL

class Singleton {
private:
    Singleton() {}
    ~Singleton() {}
public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
    void doSomething() {
        printf("Singleton instance is doing something.\n");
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
    static Shape* createShape(char type) {
        if (type == 'c') {
            return new Circle();
        } else if (type == 's') {
            return new Square();
        } else {
            return NULL;
        }
    }
};

int main() {
    srand(time(0));
    char type = rand() % 2 == 0 ? 'c' : 's';

    SINGLETON_INSTANCE;

    Singleton* singleton = Singleton::getInstance();
    singleton->doSomething();

    Shape* shape = ShapeFactory::createShape(type);
    if (shape != NULL) {
        shape->draw();
        delete shape;
    }

    return 0;
}