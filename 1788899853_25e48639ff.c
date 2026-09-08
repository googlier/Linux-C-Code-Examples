#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static struct Singleton {
    int data;
    struct Singleton* instance;
} *singleton_instance = NULL;

struct Singleton* getSingletonInstance() {
    if (singleton_instance == NULL) {
        singleton_instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        singleton_instance->data = rand() % 100;
    }
    return singleton_instance;
}

// Factory design pattern
typedef struct {
    void (*operation)();
} Operation;

Operation* createOperation(int type) {
    Operation* operation = (Operation*)malloc(sizeof(Operation));
    if (type == 1) {
        operation->operation = (void (*)())printf("Operation 1\n");
    } else if (type == 2) {
        operation->operation = (void (*)())printf("Operation 2\n");
    } else {
        operation->operation = (void (*)())printf("Unknown operation\n");
    }
    return operation;
}

// Bridge design pattern
typedef struct {
    void (*draw)();
    void (*resize)();
} Shape;

typedef struct {
    Shape shape;
    void (*setShape)(Shape*);
} ShapeDecorator;

void drawCircle(Shape* shape) {
    printf("Drawing Circle\n");
}

void resizeCircle(Shape* shape) {
    printf("Resizing Circle\n");
}

void setShape(Shape* shape) {
    shape->draw = drawCircle;
    shape->resize = resizeCircle;
}

int main() {
    srand(time(NULL));

    struct Singleton* singleton = getSingletonInstance();
    printf("Singleton data: %d\n", singleton->data);

    int operationType = rand() % 2 + 1;
    Operation* operation = createOperation(operationType);
    operation->operation();

    Shape shape;
    ShapeDecorator decorator;
    setShape(&shape);
    decorator.shape = shape;
    decorator.setShape = setShape;
    decorator.shape.draw();
    decorator.shape.resize();

    return 0;
}