#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL;

class Singleton {
public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }

    void showMessage() {
        printf("Hello, Singleton!\n");
    }

private:
    Singleton() {}
};

// Factory Method Pattern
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

    // Singleton Pattern Usage
    Singleton* singleton = Singleton::getInstance();
    singleton->showMessage();

    // Factory Method Pattern Usage
    int shapeType = rand() % 2;
    Shape* shape = shapeType == 0 ? ShapeFactory::getShape("CIRCLE") : ShapeFactory::getShape("SQUARE");
    shape->draw();

    return 0;
}