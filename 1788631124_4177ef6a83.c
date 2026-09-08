#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
    struct Singleton* getInstance() {
        if (instance == NULL) {
            instance = (struct Singleton*)malloc(sizeof(struct Singleton));
            if (instance == NULL) {
                return NULL;
            }
            instance->data = rand() % 100;
        }
        return instance;
    }
    int getData() {
        return instance->data;
    }
    void setData(int newData) {
        instance->data = newData;
    }
};

// Factory Design Pattern
struct Shape {
    virtual void draw() = 0;
};

struct Circle : public Shape {
    void draw() {
        printf("Drawing Circle\n");
    }
};

struct Square : public Shape {
    void draw() {
        printf("Drawing Square\n");
    }
};

struct ShapeFactory {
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

    // Using Singleton
    struct Singleton* singleton = Singleton::getInstance();
    printf("Singleton Data: %d\n", singleton->getData());
    singleton->setData(50);
    printf("Updated Singleton Data: %d\n", singleton->getData());

    // Using Factory
    Shape* shape = ShapeFactory::createShape("circle");
    if (shape != NULL) {
        shape->draw();
        delete shape;
    }

    shape = ShapeFactory::createShape("square");
    if (shape != NULL) {
        shape->draw();
        delete shape;
    }

    return 0;
}