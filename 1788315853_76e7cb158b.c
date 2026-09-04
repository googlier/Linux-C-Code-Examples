#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

// Singleton Design Pattern
typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;
    if (firstTime) {
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.count = ARRAY_SIZE;
        firstTime = 0;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*generate)(int);
} Shape;

int circle(int size) {
    return size * size * 3.14;
}

int square(int size) {
    return size * size;
}

Shape* createShape(char shapeType) {
    Shape* shape;
    if (shapeType == 'C') {
        shape = (Shape*)malloc(sizeof(Shape));
        shape->generate = circle;
    } else if (shapeType == 'S') {
        shape = (Shape*)malloc(sizeof(Shape));
        shape->generate = square;
    } else {
        printf("Invalid shape type\n");
        return NULL;
    }
    return shape;
}

int main() {
    Singleton* singleton = getInstance();
    printf("Random number from singleton: %d\n", singleton->data[rand() % singleton->count]);

    Shape* circleShape = createShape('C');
    printf("Area of circle with radius 5: %d\n", circleShape->generate(5));

    Shape* squareShape = createShape('S');
    printf("Area of square with side 5: %d\n", squareShape->generate(5));

    free(circleShape);
    free(squareShape);

    return 0;
}