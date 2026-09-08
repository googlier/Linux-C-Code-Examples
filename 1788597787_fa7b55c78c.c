#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern

// Singleton instance
static int* instance = NULL;

// Singleton method
int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand();
    }
    return instance;
}

// Factory Method Pattern

// Shape interface
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

// Circle implementation
typedef struct Circle {
    Shape base;
} Circle;

void drawCircle(Shape* shape) {
    printf("Drawing a Circle\n");
}

void Circle_init(Circle* circle) {
    circle->base.draw = drawCircle;
}

// Rectangle implementation
typedef struct Rectangle {
    Shape base;
} Rectangle;

void drawRectangle(Shape* shape) {
    printf("Drawing a Rectangle\n");
}

void Rectangle_init(Rectangle* rectangle) {
    rectangle->base.draw = drawRectangle;
}

// Factory method
Shape* createShape(const char* shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        Circle* circle = (Circle*)malloc(sizeof(Circle));
        Circle_init(circle);
        return (Shape*)circle;
    } else if (strcmp(shapeType, "rectangle") == 0) {
        Rectangle* rectangle = (Rectangle*)malloc(sizeof(Rectangle));
        Rectangle_init(rectangle);
        return (Shape*)rectangle;
    }
    return NULL;
}

// Main function
int main() {
    srand(time(NULL));

    // Singleton usage
    printf("Singleton value: %d\n", *getInstance());

    // Factory method usage
    Shape* shape = createShape("circle");
    shape->draw(shape);
    free(shape);

    shape = createShape("rectangle");
    shape->draw(shape);
    free(shape);

    return 0;
}