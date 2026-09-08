#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    static struct Singleton* getInstance();
    void showMessage();
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
private:
    static struct Singleton* instance;
    Singleton() {}
};

struct Singleton* Singleton::instance = nullptr;

struct Singleton* Singleton::getInstance() {
    if (instance == nullptr) {
        instance = new Singleton();
    }
    return instance;
}

void Singleton::showMessage() {
    printf("Hello, I am a Singleton!\n");
}

// Factory Pattern
enum ShapeType {
    CIRCLE,
    SQUARE
};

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

struct ShapeFactory {
    static Shape* getShape(ShapeType type);
};

Shape* ShapeFactory::getShape(ShapeType type) {
    switch (type) {
        case CIRCLE:
            return new Circle();
        case SQUARE:
            return new Square();
        default:
            return nullptr;
    }
}

int main() {
    srand(time(0));

    // Singleton usage
    Singleton* singleton = Singleton::getInstance();
    singleton->showMessage();

    // Factory usage
    ShapeType shapeType = (ShapeType)rand() % 2;
    Shape* shape = ShapeFactory::getShape(shapeType);
    if (shape) {
        shape->draw();
        delete shape;
    }

    return 0;
}