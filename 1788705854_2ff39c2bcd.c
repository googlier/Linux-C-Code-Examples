#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
} Circle;

typedef struct Rectangle {
    Shape shape;
} Rectangle;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawRectangle(void) {
    printf("Drawing Rectangle\n");
}

Shape* createShape(char* type) {
    if (strcmp(type, "CIRCLE") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Circle));
        shape->draw = drawCircle;
        return shape;
    } else if (strcmp(type, "RECTANGLE") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Rectangle));
        shape->draw = drawRectangle;
        return shape;
    }
    return NULL;
}

// Bridge Pattern
typedef struct DrawingAPI {
    void (*drawShape)(Shape*);
} DrawingAPI;

typedef struct DrawingAPI1 {
    DrawingAPI drawingAPI;
} DrawingAPI1;

typedef struct DrawingAPI2 {
    DrawingAPI drawingAPI;
} DrawingAPI2;

void drawShapeAPI1(Shape* shape) {
    printf("Drawing Shape using API 1\n");
}

void drawShapeAPI2(Shape* shape) {
    printf("Drawing Shape using API 2\n");
}

void setDrawingAPI1(DrawingAPI* drawingAPI) {
    DrawingAPI1* api1 = (DrawingAPI1*)drawingAPI;
    api1->drawingAPI.drawShape = drawShapeAPI1;
}

void setDrawingAPI2(DrawingAPI* drawingAPI) {
    DrawingAPI2* api2 = (DrawingAPI2*)drawingAPI;
    api2->drawingAPI.drawShape = drawShapeAPI2;
}

// Bridge Pattern usage
int main() {
    srand(time(NULL));

    DrawingAPI* api1 = (DrawingAPI*)malloc(sizeof(DrawingAPI1));
    setDrawingAPI1(api1);

    DrawingAPI* api2 = (DrawingAPI*)malloc(sizeof(DrawingAPI2));
    setDrawingAPI2(api2);

    Shape* circle = createShape("CIRCLE");
    circle->shape.draw = api1->drawShape;
    circle->shape.draw();

    Shape* rectangle = createShape("RECTANGLE");
    rectangle->shape.draw = api2->drawShape;
    rectangle->shape.draw();

    free(circle);
    free(rectangle);
    free(api1);
    free(api2);

    return 0;
}