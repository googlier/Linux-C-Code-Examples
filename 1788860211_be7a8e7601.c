#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
struct Singleton {
    static struct Singleton* instance;
    int data[SIZE];
    struct Singleton() {
        srand(time(NULL));
        for(int i = 0; i < SIZE; i++) {
            data[i] = rand() % 100;
        }
    }
    static struct Singleton* getInstance() {
        if(instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
};
struct Singleton* Singleton::instance = NULL;

// Factory Method Pattern
struct Shape {
    virtual void draw() = 0;
    virtual ~Shape() {}
};

struct Circle : public Shape {
    void draw() override {
        printf("Drawing a Circle\n");
    }
};

struct Square : public Shape {
    void draw() override {
        printf("Drawing a Square\n");
    }
};

class ShapeFactory {
public:
    static Shape* createShape(const std::string& shapeType) {
        if(shapeType == "CIRCLE") {
            return new Circle();
        } else if(shapeType == "SQUARE") {
            return new Square();
        }
        return NULL;
    }
};

int main() {
    // Singleton Pattern Usage
    struct Singleton* singleton = Singleton::getInstance();
    for(int i = 0; i < SIZE; i++) {
        printf("Singleton Data %d: %d\n", i, singleton->data[i]);
    }

    // Factory Method Pattern Usage
    Shape* circle = ShapeFactory::createShape("CIRCLE");
    Shape* square = ShapeFactory::createShape("SQUARE");
    circle->draw();
    square->draw();

    delete circle;
    delete square;

    return 0;
}