#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

void setData(Singleton *s, int data) {
    s->data = data;
}

int getData(Singleton *s) {
    return s->data;
}

// Factory Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    void draw(void);
} Circle;

typedef struct Rectangle {
    void draw(void);
} Rectangle;

void Circle_draw(void) {
    printf("Drawing Circle\n");
}

void Rectangle_draw(void) {
    printf("Drawing Rectangle\n");
}

Shape* createShape(char type) {
    Shape *shape = NULL;
    if (type == 'C') {
        shape = (Shape*)malloc(sizeof(Circle));
        shape->draw = Circle_draw;
    } else if (type == 'R') {
        shape = (Shape*)malloc(sizeof(Rectangle));
        shape->draw = Rectangle_draw;
    }
    return shape;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

typedef struct Context {
    Strategy *strategy;
    int data;
} Context;

void strategy1(int data) {
    printf("Strategy 1: %d\n", data * 2);
}

void strategy2(int data) {
    printf("Strategy 2: %d\n", data + 10);
}

void Context_setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void Context_execute(Context *context) {
    context->strategy->execute(context->data);
}

int main() {
    srand(time(NULL));

    // Singleton
    Singleton *singleton = getInstance();
    setData(singleton, 42);
    printf("Singleton Data: %d\n", getData(singleton));

    // Factory
    char shapeType = rand() % 2 == 0 ? 'C' : 'R';
    Shape *shape = createShape(shapeType);
    shape->draw();

    // Strategy
    Context context;
    context.data = 5;
    Strategy *strategy = rand() % 2 == 0 ? (Strategy*)&strategy1 : (Strategy*)&strategy2;
    Context_setStrategy(&context, strategy);
    Context_execute(&context);

    return 0;
}