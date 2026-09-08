#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Design Pattern: Factory Method
typedef struct {
    void (*print)(void);
} Shape;

Shape* createShape(char type) {
    if (type == 'C') {
        return (Shape*)malloc(sizeof(Shape));
    } else if (type == 'T') {
        return (Shape*)malloc(sizeof(Shape));
    } else {
        return NULL;
    }
}

void Circle_print(void) {
    printf("Circle\n");
}

void Triangle_print(void) {
    printf("Triangle\n");
}

void (*Circle_methods[])(void) = {Circle_print};
void (*Triangle_methods[])(void) = {Triangle_print};

Shape* Circle_new(void) {
    Shape* shape = createShape('C');
    shape->print = Circle_methods[0];
    return shape;
}

Shape* Triangle_new(void) {
    Shape* shape = createShape('T');
    shape->print = Triangle_methods[0];
    return shape;
}

int main() {
    srand(time(NULL));
    char type = 'C' + rand() % 2; // Randomly choose between 'C' (Circle) and 'T' (Triangle)
    
    Shape* shape = (type == 'C') ? Circle_new() : Triangle_new();
    shape->print();
    
    free(shape);
    return 0;
}