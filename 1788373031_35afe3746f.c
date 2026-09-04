#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
} Circle;

typedef struct Square {
    Shape shape;
} Square;

void drawCircle(void) {
    printf("Drawing a Circle\n");
}

void drawSquare(void) {
    printf("Drawing a Square\n");
}

Shape* createShape(char type) {
    if (type == 'c') {
        Circle* circle = (Circle*)malloc(sizeof(Circle));
        circle->shape.draw = drawCircle;
        return (Shape*)circle;
    } else if (type == 's') {
        Square* square = (Square*)malloc(sizeof(Square));
        square->shape.draw = drawSquare;
        return (Shape*)square;
    }
    return NULL;
}

// Strategy Design Pattern
typedef struct DrawingContext {
    Shape* shape;
} DrawingContext;

void setShape(DrawingContext* context, Shape* shape) {
    context->shape = shape;
}

void draw(DrawingContext* context) {
    context->shape->draw();
}

int main() {
    srand(time(0));
    int data = rand() % 100;
    Singleton* singleton = getInstance(data);
    printf("Singleton Data: %d\n", singleton->data);

    char shapeType = rand() % 2 == 0 ? 'c' : 's';
    Shape* shape = createShape(shapeType);
    DrawingContext context;
    setShape(&context, shape);
    draw(&context);

    free(singleton);
    free(shape);

    return 0;
}