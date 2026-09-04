#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonClass Singleton

class Singleton {
private:
    static Singleton* instance;
    int data;

    Singleton() : data(0) {}
public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }

    int getData() {
        return data;
    }

    void setData(int value) {
        data = value;
    }
};

Singleton* Singleton::instance = NULL;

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
    static Shape* getShape(const char* shapeType) {
        if (strcmp(shapeType, "CIRCLE") == 0) {
            return new Circle();
        } else if (strcmp(shapeType, "SQUARE") == 0) {
            return new Square();
        }
        return NULL;
    }
};

int main() {
    srand(time(0));

    // Using Singleton Pattern
    Singleton* singleton = Singleton::getInstance();
    singleton->setData(rand() % 100);
    printf("Singleton Data: %d\n", singleton->getData());

    // Using Factory Pattern
    char shapeType[10];
    strcpy(shapeType, "CIRCLE");
    Shape* shape = ShapeFactory::getShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        delete shape;
    }

    return 0;
}