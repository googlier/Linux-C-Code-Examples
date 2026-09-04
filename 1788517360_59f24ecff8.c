#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
static int *instance = NULL;
int *get_instance() {
    if(instance == NULL) {
        instance = (int *)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing a Circle\n");
}

void drawSquare(void) {
    printf("Drawing a Square\n");
}

Shape* createShape(char type) {
    Shape* shape = (Shape*)malloc(sizeof(Shape));
    if(type == 'C') {
        shape->draw = drawCircle;
    } else if(type == 'S') {
        shape->draw = drawSquare;
    } else {
        shape->draw = NULL;
    }
    return shape;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    int *singletonInstance = get_instance();
    printf("Singleton Instance: %d\n", *singletonInstance);

    // Factory Pattern Usage
    char shapeType = (rand() % 2 == 0) ? 'C' : 'S';
    Shape* shape = createShape(shapeType);
    if(shape->draw != NULL) {
        shape->draw();
    } else {
        printf("Invalid Shape Type\n");
    }

    free(shape);
    return 0;
}