#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getSingleton() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance != NULL) {
            instance->data = rand() % 100;
        }
    }
    return instance;
}

// Factory Method Design Pattern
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
    static Shape* createShape(char type) {
        if (type == 'C') return new Circle();
        if (type == 'S') return new Square();
        return NULL;
    }
};

int main() {
    srand(time(NULL));

    struct Singleton* singleton = getSingleton();
    printf("Singleton Data: %d\n", singleton->data);

    char shapeType = rand() % 2 ? 'C' : 'S';
    Shape* shape = ShapeFactory::createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        delete shape;
    }

    return 0;
}