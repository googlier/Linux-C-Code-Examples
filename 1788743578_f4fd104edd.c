#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct {
    int (*create)();
} Shape;

typedef struct {
    void (*draw)();
} Circle;

typedef struct {
    void (*draw)();
} Square;

Circle* createCircle() {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->draw = (void (*)())printf;
    return circle;
}

Square* createSquare() {
    Square* square = (Square*)malloc(sizeof(Square));
    square->draw = (void (*)())printf;
    return square;
}

Shape* ShapeFactory(int choice) {
    if (choice == 0)
        return (Shape*)createCircle();
    else
        return (Shape*)createSquare();
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    Shape* shape = ShapeFactory(choice);
    shape->draw("Drawing %s\n", (choice == 0) ? "Circle" : "Square");

    free(shape);
    return 0;
}