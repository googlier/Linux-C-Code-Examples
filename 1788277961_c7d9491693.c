#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory design pattern
typedef struct {
    void (*create)();
} ShapeFactory;

void createCircle() {
    printf("Circle created\n");
}

void createSquare() {
    printf("Square created\n");
}

ShapeFactory shapeFactory[] = {
    {createCircle},
    {createSquare}
};

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    shapeFactory[choice].create();
    return 0;
}