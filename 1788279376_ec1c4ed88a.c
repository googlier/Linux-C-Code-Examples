#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* factory_method(const char* type) {
    if (type == NULL) return NULL;
    if (strcmp(type, "circle") == 0) {
        double radius = rand() % 100 + 1;
        double area = 3.14159 * radius * radius;
        printf("Circle Area: %f\n", area);
        return malloc(sizeof(double));
    } else if (strcmp(type, "square") == 0) {
        int side = rand() % 100 + 1;
        int area = side * side;
        printf("Square Area: %d\n", area);
        return malloc(sizeof(int));
    } else {
        printf("Unknown shape type\n");
        return NULL;
    }
}

int main() {
    srand(time(NULL));
    const char* shape_types[] = {"circle", "square"};
    for (int i = 0; i < 5; i++) {
        factory_method(shape_types[rand() % 2]);
    }
    return 0;
}