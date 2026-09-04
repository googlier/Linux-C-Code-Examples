#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL

class Singleton {
public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }

    void showMessage() {
        printf("Singleton instance says: Hello, world!\n");
    }

private:
    Singleton() {}
    ~Singleton() {}
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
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
        printf("Drawing Circle\n");
    }
};

class Square : public Shape {
public:
    void draw() override {
        printf("Drawing Square\n");
    }
};

class ShapeFactory {
public:
    static Shape* createShape(const std::string& shapeType) {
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

    // Factory Pattern Usage
    std::string shapeType;
    int num = rand() % 2;
    if (num == 0) {
        shapeType = "CIRCLE";
    } else {
        shapeType = "SQUARE";
    }

    Shape* shape = ShapeFactory::createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        delete shape;
    }

    return 0;
}