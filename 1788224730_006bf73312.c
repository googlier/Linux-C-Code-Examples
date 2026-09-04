#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    static struct Singleton* instance;
    int data;

    struct Singleton* getInstance() {
        if (instance == NULL) {
            instance = (struct Singleton*)malloc(sizeof(struct Singleton));
            instance->data = rand() % 100;
        }
        return instance;
    }
};

struct Singleton* Singleton::instance = NULL;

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
    static Shape* createShape(int choice) {
        if (choice == 1) {
            return new Circle();
        } else if (choice == 2) {
            return new Square();
        }
        return NULL;
    }
};

int main() {
    srand(time(NULL));
    struct Singleton* singleton = Singleton::getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    int choice = rand() % 2 + 1;
    Shape* shape = ShapeFactory::createShape(choice);
    if (shape != NULL) {
        shape->draw();
        delete shape;
    }

    return 0;
}