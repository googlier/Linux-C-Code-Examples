#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory method design pattern
struct Shape {
    virtual void draw() = 0;
};

struct Circle : public Shape {
    void draw() {
        printf("Drawing a Circle\n");
    }
};

struct Square : public Shape {
    void draw() {
        printf("Drawing a Square\n");
    }
};

Shape* createShape(const char* shapeType) {
    if (strcmp(shapeType, "Circle") == 0) {
        return new Circle();
    } else if (strcmp(shapeType, "Square") == 0) {
        return new Square();
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    struct Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    Shape* shape = createShape("Circle");
    shape->draw();

    shape = createShape("Square");
    shape->draw();

    free(shape);
    return 0;
}