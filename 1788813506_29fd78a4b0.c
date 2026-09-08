#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
class Singleton {
private:
    static Singleton* instance;
    Singleton() {}
public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
    void showMessage() {
        printf("Singleton Pattern\n");
    }
};
Singleton* Singleton::instance = NULL;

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

    // Singleton Pattern
    Singleton* singleton = Singleton::getInstance();
    singleton->showMessage();

    // Factory Pattern
    ShapeFactory shapeFactory;
    Shape* shapes[SIZE];
    for (int i = 0; i < SIZE; i++) {
        int choice = rand() % 2;
        if (choice == 0) {
            shapes[i] = shapeFactory.getShape("CIRCLE");
        } else {
            shapes[i] = shapeFactory.getShape("SQUARE");
        }
        shapes[i]->draw();
        delete shapes[i];
    }

    return 0;
}