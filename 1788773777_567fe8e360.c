#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int length;
    int width;
} Rectangle;

typedef struct {
    int radius;
} Circle;

typedef struct {
    int *elements;
    int size;
} Array;

Rectangle createRectangle(int length, int width) {
    Rectangle rect;
    rect.length = length;
    rect.width = width;
    return rect;
}

Circle createCircle(int radius) {
    Circle circ;
    circ.radius = radius;
    return circ;
}

Array createArray(int size) {
    Array arr;
    arr.elements = (int *)malloc(size * sizeof(int));
    arr.size = size;
    return arr;
}

void setArrayElement(Array arr, int index, int value) {
    if (index >= 0 && index < arr.size) {
        arr.elements[index] = value;
    }
}

int getArrayElement(Array arr, int index) {
    if (index >= 0 && index < arr.size) {
        return arr.elements[index];
    }
    return -1;
}

int main() {
    Rectangle rect = createRectangle(5, 10);
    Circle circ = createCircle(7);
    Array arr = createArray(5);

    setArrayElement(arr, 0, 10);
    setArrayElement(arr, 1, 20);
    setArrayElement(arr, 2, 30);
    setArrayElement(arr, 3, 40);
    setArrayElement(arr, 4, 50);

    int sum = getArrayElement(arr, 0) + getArrayElement(arr, 1) + getArrayElement(arr, 2) + getArrayElement(arr, 3) + getArrayElement(arr, 4);

    printf("Rectangle area: %d\n", rect.length * rect.width);
    printf("Circle area: %f\n", circ.radius * circ.radius * 3.14);
    printf("Sum of array elements: %d\n", sum);

    free(arr.elements);

    return 0;
}