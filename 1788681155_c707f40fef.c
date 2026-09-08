#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Factory pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
    int radius;
} Circle;

typedef struct Square {
    Shape shape;
    int side;
} Square;

void drawCircle(void) {
    printf("Drawing a circle\n");
}

void drawSquare(void) {
    printf("Drawing a square\n");
}

Shape* createCircle(int radius) {
    Circle* circle = (Circle*)malloc(sizeof(Circle));
    circle->shape.draw = drawCircle;
    circle->radius = radius;
    return (Shape*)circle;
}

Shape* createSquare(int side) {
    Square* square = (Square*)malloc(sizeof(Square));
    square->shape.draw = drawSquare;
    square->side = side;
    return (Shape*)square;
}

int main() {
    int choice, radius, side;
    Shape* shape;

    printf("Choose shape (1: Circle, 2: Square): ");
    scanf("%d", &choice);

    if (choice == 1) {
        printf("Enter radius: ");
        scanf("%d", &radius);
        shape = createCircle(radius);
    } else if (choice == 2) {
        printf("Enter side: ");
        scanf("%d", &side);
        shape = createSquare(side);
    } else {
        printf("Invalid choice\n");
        return 1;
    }

    shape->draw();

    free(shape);
    return 0;
}