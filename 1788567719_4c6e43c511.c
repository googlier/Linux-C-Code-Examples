#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* Singleton::getInstance(int data) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = data;
    }
    return instance;
}

// Factory Pattern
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
    static Shape* getShape(char type) {
        if (type == 'C') {
            return new Circle();
        } else if (type == 'S') {
            return new Square();
        } else {
            return NULL;
        }
    }
};

int main() {
    srand(time(0));
    int data = rand() % 100;
    struct Singleton* singleton = Singleton::getInstance(data);
    printf("Singleton Data: %d\n", singleton->data);

    char shapeType = rand() % 2 == 0 ? 'C' : 'S';
    Shape* shape = ShapeFactory::getShape(shapeType);
    if (shape != NULL) {
        shape->draw();
    } else {
        printf("Invalid Shape Type\n");
    }

    return 0;
}