#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
    }
    return instance.instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(char type) {
    if (type == 'C') {
        Shape* shape = malloc(sizeof(Shape));
        shape->draw = drawCircle;
        return shape;
    } else if (type == 'S') {
        Shape* shape = malloc(sizeof(Shape));
        shape->draw = drawSquare;
        return shape;
    }
    return NULL;
}

// Bridge Design Pattern
typedef struct DrawingAPI {
    void (*drawLine)(int x1, int y1, int x2, int y2);
    void (*drawCircle)(int x, int y, int radius);
} DrawingAPI;

typedef struct ShapeImpl {
    DrawingAPI* drawingAPI;
    void (*draw)(struct ShapeImpl*);
} ShapeImpl;

void drawLineImpl(ShapeImpl* shape) {
    shape->drawingAPI->drawLine(0, 0, 100, 100);
}

void drawCircleImpl(ShapeImpl* shape) {
    shape->drawingAPI->drawCircle(50, 50, 50);
}

void shapeImplDraw(ShapeImpl* shape) {
    if (strcmp(shape->drawingAPI->drawingAPIName, "DrawingAPI1") == 0) {
        drawLineImpl(shape);
        drawCircleImpl(shape);
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getSingletonInstance();
    singleton->value = rand() % 100;
    printf("Singleton Value: %d\n", singleton->value);

    char shapeType = 'C' + (rand() % 2);
    Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
    }

    DrawingAPI drawingAPI1 = { .drawLine = NULL, .drawCircle = NULL };
    DrawingAPI drawingAPI2 = { .drawLine = NULL, .drawCircle = NULL };

    ShapeImpl shape1 = { .drawingAPI = &drawingAPI1, .draw = shapeImplDraw };
    shape1.drawingAPI->drawingAPIName = "DrawingAPI1";

    shapeImplDraw(&shape1);

    return 0;
}