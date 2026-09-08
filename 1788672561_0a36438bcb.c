#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
struct Singleton {
    static struct Singleton* instance;
    int data;
    struct Singleton() {
        srand(time(NULL));
        data = rand() % 100;
    }
    static struct Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
};
struct Singleton* Singleton::instance = NULL;

// Factory Design Pattern
enum ShapeType { CIRCLE, SQUARE, RECTANGLE };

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

struct Rectangle : public Shape {
    void draw() {
        printf("Drawing Rectangle\n");
    }
};

struct ShapeFactory {
    static Shape* getShape(ShapeType type) {
        switch(type) {
            case CIRCLE:
                return new Circle();
            case SQUARE:
                return new Square();
            case RECTANGLE:
                return new Rectangle();
            default:
                return NULL;
        }
    }
};

int main() {
    // Singleton Pattern Usage
    struct Singleton* singleton = Singleton::getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Pattern Usage
    enum ShapeType shapes[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        shapes[i] = rand() % 3;
    }

    Shape* shapesArray[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        shapesArray[i] = ShapeFactory::getShape(shapes[i]);
    }

    for (int i = 0; i < ARRAY_SIZE; i++) {
        shapesArray[i]->draw();
        delete shapesArray[i];
    }

    return 0;
}