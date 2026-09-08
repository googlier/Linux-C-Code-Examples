#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
    Singleton(int d) : data(d) {}
    static struct Singleton* getInstance(int d) {
        if (instance == NULL) {
            instance = new Singleton(d);
        }
        return instance;
    }
};

struct Singleton* Singleton::instance = NULL;

// Factory Design Pattern
struct Shape {
    virtual void draw() = 0;
};

struct Circle : public Shape {
    void draw() { printf("Drawing Circle\n"); }
};

struct Square : public Shape {
    void draw() { printf("Drawing Square\n"); }
};

struct ShapeFactory {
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
    int data = rand() % 100;
    Singleton* singletonInstance = Singleton::getInstance(data);
    printf("Singleton Data: %d\n", singletonInstance->data);

    std::string shapeType = rand() % 2 == 0 ? "CIRCLE" : "SQUARE";
    Shape* shape = ShapeFactory::getShape(shapeType);
    if (shape) {
        shape->draw();
        delete shape;
    }

    return 0;
}