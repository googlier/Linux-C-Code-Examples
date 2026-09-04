#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* FactoryCreate(int type);
void FactoryDestroy(void* obj);

typedef struct {
    void (*Draw)(void*);
} Shape;

void CircleDraw(void* obj) {
    printf("Drawing a Circle\n");
}

void SquareDraw(void* obj) {
    printf("Drawing a Square\n");
}

Shape* CircleCreate() {
    Shape* shape = (Shape*)malloc(sizeof(Shape));
    shape->Draw = CircleDraw;
    return shape;
}

Shape* SquareCreate() {
    Shape* shape = (Shape*)malloc(sizeof(Shape));
    shape->Draw = SquareDraw;
    return shape;
}

void FactoryDestroy(void* obj) {
    free(obj);
}

int main() {
    srand(time(NULL));
    int type = rand() % 2;

    Shape* shape = FactoryCreate(type);
    shape->Draw(shape);
    FactoryDestroy(shape);

    return 0;
}