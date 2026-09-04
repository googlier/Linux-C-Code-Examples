#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Pattern
struct Singleton {
    static struct Singleton* instance;
    int data;
    Singleton(int d) : data(d) {}
};
struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance(int data) {
    if (Singleton::instance == NULL) {
        Singleton::instance = new Singleton(data);
    }
    return Singleton::instance;
}

// Factory Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawSquare(void) {
    printf("Drawing Square\n");
}

Shape* createShape(char type) {
    if (type == 'C') {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (type == 'S') {
        Shape* square = (Shape*)malloc(sizeof(Shape));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

// Problem: Generate an array of random integers, find the maximum and minimum values, and print them
int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 1000;
    }

    int maxVal = arr[0];
    int minVal = arr[0];
    for (int i = 1; i < ARRAY_SIZE; i++) {
        if (arr[i] > maxVal) {
            maxVal = arr[i];
        }
        if (arr[i] < minVal) {
            minVal = arr[i];
        }
    }

    printf("Max Value: %d\n", maxVal);
    printf("Min Value: %d\n", minVal);

    return 0;
}