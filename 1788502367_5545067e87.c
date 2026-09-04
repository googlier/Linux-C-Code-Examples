#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Factory pattern implementation
typedef struct {
    void (*create)(int);
} Shape;

void createCircle(int size) {
    printf("Circle of size %d\n", size);
}

void createSquare(int size) {
    printf("Square of size %d\n", size);
}

Shape* shapeFactory(char type) {
    Shape* shape = (Shape*)malloc(sizeof(Shape));
    if (type == 'C') {
        shape->create = createCircle;
    } else if (type == 'S') {
        shape->create = createSquare;
    }
    return shape;
}

int main() {
    srand(time(0));
    char shapeType = rand() % 2 == 0 ? 'C' : 'S';
    int size = rand() % MAX_NUM + 1;
    Shape* shape = shapeFactory(shapeType);
    shape->create(size);
    free(shape);
    return 0;
}