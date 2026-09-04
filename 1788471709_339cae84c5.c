#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory pattern
typedef struct {
    void (*create)();
} Shape;

void createCircle() {
    printf("Circle created\n");
}

void createSquare() {
    printf("Square created\n");
}

Shape shapes[2] = {{createCircle}, {createSquare}};

void (*getShape(int type))() {
    return shapes[type].create;
}

int main() {
    srand(time(0));
    int choice = rand() % 2;
    getShape(choice)();
    return 0;
}