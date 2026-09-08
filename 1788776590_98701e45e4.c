#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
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
    virtual Shape* createShape() = 0;
};

struct CircleFactory : public ShapeFactory {
    Shape* createShape() {
        return new Circle();
    }
};

struct SquareFactory : public ShapeFactory {
    Shape* createShape() {
        return new Square();
    }
};

int main() {
    srand(time(NULL));

    struct Singleton* singletonInstance = getInstance();
    printf("Singleton data: %d\n", singletonInstance->data);

    struct ShapeFactory* factory;
    if (rand() % 2 == 0) {
        factory = new CircleFactory();
    } else {
        factory = new SquareFactory();
    }

    struct Shape* shape = factory->createShape();
    shape->draw();

    free(shape);
    if (factory != NULL) {
        free(factory);
    }

    return 0;
}