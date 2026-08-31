#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int data;
    struct Singleton * (*getInstance)();
    void (*setData)(int);
    int (*getData)();
};

struct Singleton* getInstance() {
    if(instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->getInstance = getInstance;
        instance->setData = setData;
        instance->getData = getData;
    }
    return instance;
}

void setData(int newData) {
    instance->data = newData;
}

int getData() {
    return instance->data;
}

// Factory Design Pattern
typedef struct {
    void (*generate)();
} Shape;

void generateCircle() {
    printf("Circle generated\n");
}

void generateSquare() {
    printf("Square generated\n");
}

Shape* createShape(int shapeType) {
    if(shapeType == 0) {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->generate = generateCircle;
        return circle;
    } else if(shapeType == 1) {
        Shape* square = (Shape*)malloc(sizeof(Shape));
        square->generate = generateSquare;
        return square;
    }
    return NULL;
}

int main() {
    srand(time(0));

    Shape* shape = createShape(rand() % 2);
    shape->generate();

    struct Singleton* singleton = getInstance();
    singleton->setData(rand());
    printf("Singleton data: %d\n", singleton->getData());

    return 0;
}