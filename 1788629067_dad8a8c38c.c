#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
    }
    return instance;
}

// Factory Pattern
typedef struct Shape {
    void (*draw)();
} Shape;

typedef struct Circle {
    Shape shape;
    int radius;
} Circle;

typedef struct Rectangle {
    Shape shape;
    int width;
    int height;
} Rectangle;

void drawCircle() {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->radius = rand() % 100;
    printf("Drawing Circle with radius: %d\n", circle->radius);
}

void drawRectangle() {
    Rectangle* rectangle = (Rectangle*)malloc(sizeof(Rectangle));
    rectangle->width = rand() % 100;
    rectangle->height = rand() % 100;
    printf("Drawing Rectangle with width: %d and height: %d\n", rectangle->width, rectangle->height);
}

Shape* createShape(char* type) {
    if (strcmp(type, "circle") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
        return shape;
    } else if (strcmp(type, "rectangle") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawRectangle;
        return shape;
    }
    return NULL;
}

// Strategy Pattern
typedef struct DrawingStrategy {
    void (*draw)(Shape*);
} DrawingStrategy;

void simpleDraw(Shape* shape) {
    shape->draw();
}

void advancedDraw(Shape* shape) {
    shape->draw();
    printf("Drawing in advanced mode\n");
}

DrawingStrategy simpleStrategy = { simpleDraw };
DrawingStrategy advancedStrategy = { advancedDraw };

// Context Pattern
typedef struct DrawingContext {
    DrawingStrategy* strategy;
    Shape* shape;
} DrawingContext;

void setStrategy(DrawingContext* context, DrawingStrategy* strategy) {
    context->strategy = strategy;
}

void draw(DrawingContext* context) {
    context->strategy->draw(context->shape);
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Shape* shape = createShape("circle");
    DrawingContext context = { &simpleStrategy, shape };
    draw(&context);

    setStrategy(&context, &advancedStrategy);
    draw(&context);

    return 0;
}