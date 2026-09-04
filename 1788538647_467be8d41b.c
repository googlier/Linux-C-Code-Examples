#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
    struct Singleton* getInstance() {
        if (instance == NULL) {
            instance = (struct Singleton*)malloc(sizeof(struct Singleton));
            instance->data = rand() % 100;
        }
        return instance;
    }
    void displayData() {
        printf("Data: %d\n", data);
    }
};
struct Singleton* Singleton::instance = NULL;

// Factory Design Pattern
struct Shape {
    virtual void draw() = 0;
};
struct Circle : public Shape {
    void draw() override {
        printf("Drawing Circle\n");
    }
};
struct Square : public Shape {
    void draw() override {
        printf("Drawing Square\n");
    }
};
struct ShapeFactory {
    static Shape* getShape(char shapeType) {
        if (shapeType == 'C') {
            return new Circle();
        } else if (shapeType == 'S') {
            return new Square();
        }
        return NULL;
    }
};

int main() {
    srand(time(0));
    struct Singleton* singleton = Singleton::getInstance();
    singleton->displayData();

    char shapeType = 'C' + rand() % 2; // Randomly choose 'C' or 'S'
    Shape* shape = ShapeFactory::getShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        delete shape;
    }

    return 0;
}