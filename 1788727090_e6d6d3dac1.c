#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Factory pattern interface
typedef struct {
    void (*create)(int);
} ShapeFactory;

// Concrete product: Circle
typedef struct {
    ShapeFactory base;
    int radius;
} Circle;

// Concrete product: Square
typedef struct {
    ShapeFactory base;
    int side;
} Square;

// Concrete product: Rectangle
typedef struct {
    ShapeFactory base;
    int width;
    int height;
} Rectangle;

// Factory method implementation for Circle
void createCircle(int radius) {
    Circle *circle = (Circle *)malloc(sizeof(Circle));
    circle->base.create = createCircle;
    circle->radius = radius;
    printf("Circle with radius %d created\n", circle->radius);
    free(circle);
}

// Factory method implementation for Square
void createSquare(int side) {
    Square *square = (Square *)malloc(sizeof(Square));
    square->base.create = createSquare;
    square->side = side;
    printf("Square with side %d created\n", square->side);
    free(square);
}

// Factory method implementation for Rectangle
void createRectangle(int width, int height) {
    Rectangle *rectangle = (Rectangle *)malloc(sizeof(Rectangle));
    rectangle->base.create = createRectangle;
    rectangle->width = width;
    rectangle->height = height;
    printf("Rectangle with width %d and height %d created\n", rectangle->width, rectangle->height);
    free(rectangle);
}

// Factory class implementation
ShapeFactory circleFactory = {createCircle};
ShapeFactory squareFactory = {createSquare};
ShapeFactory rectangleFactory = {createRectangle};

int main() {
    srand(time(NULL));
    ShapeFactory *factories[] = {&circleFactory, &squareFactory, &rectangleFactory};
    int randomIndex = rand() % 3;

    printf("Randomly selected shape factory: ");
    if (randomIndex == 0) {
        printf("Circle Factory\n");
        factories[0]->create(rand() % 10 + 1);
    } else if (randomIndex == 1) {
        printf("Square Factory\n");
        factories[1]->create(rand() % 10 + 1);
    } else {
        printf("Rectangle Factory\n");
        factories[2]->create(rand() % 10 + 1, rand() % 10 + 1);
    }

    return 0;
}