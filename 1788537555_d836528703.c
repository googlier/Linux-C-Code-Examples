#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* createObject(const char* type) {
    if (strcmp(type, "circle") == 0) {
        double* obj = malloc(sizeof(double));
        *obj = rand() % 100;
        return obj;
    } else if (strcmp(type, "square") == 0) {
        int* obj = malloc(sizeof(int));
        *obj = rand() % 100;
        return obj;
    } else {
        return NULL;
    }
}

void destroyObject(void* obj, const char* type) {
    if (strcmp(type, "circle") == 0) {
        free(obj);
    } else if (strcmp(type, "square") == 0) {
        free(obj);
    }
}

double calculateArea(void* obj, const char* type) {
    if (strcmp(type, "circle") == 0) {
        double radius = *(double*)obj;
        return 3.14159 * radius * radius;
    } else if (strcmp(type, "square") == 0) {
        int side = *(int*)obj;
        return side * side;
    } else {
        return -1;
    }
}

int main() {
    srand(time(NULL));

    void* circle = createObject("circle");
    void* square = createObject("square");

    printf("Circle area: %f\n", calculateArea(circle, "circle"));
    printf("Square area: %d\n", (int)calculateArea(square, "square"));

    destroyObject(circle, "circle");
    destroyObject(square, "square");

    return 0;
}