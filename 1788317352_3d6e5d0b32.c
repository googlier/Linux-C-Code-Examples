#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Pattern
typedef struct {
    void (*generate)(void);
} Shape;

void circleGenerate(void) {
    printf("Circle\n");
}

void squareGenerate(void) {
    printf("Square\n");
}

Shape shapes[] = {{circleGenerate}, {squareGenerate}};

Shape* createShape(int type) {
    return &shapes[type];
}

// Singleton Pattern
static Shape* instance = NULL;

Shape* getInstance(int type) {
    if (instance == NULL) {
        instance = createShape(type);
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int type = rand() % 2;
    Shape* shape = getInstance(type);
    shape->generate();
    return 0;
}