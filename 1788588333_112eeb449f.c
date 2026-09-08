#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* Factory(const char* type) {
    if (strcmp(type, "Circle") == 0) {
        return malloc(sizeof(int));
    } else if (strcmp(type, "Square") == 0) {
        return malloc(sizeof(int) * 2);
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));

    const char* shapes[] = {"Circle", "Square"};
    int num_shapes = sizeof(shapes) / sizeof(shapes[0]);

    for (int i = 0; i < 5; i++) {
        int shape_type = rand() % num_shapes;
        void* shape = Factory(shapes[shape_type]);

        if (shape_type == 0) {
            // Circle
            int radius = rand() % 10;
            *(int*)shape = radius;
            printf("Circle with radius %d\n", radius);
        } else if (shape_type == 1) {
            // Square
            int side = rand() % 10;
            int* sides = (int*)shape;
            sides[0] = side;
            sides[1] = side;
            printf("Square with side %d\n", side);
        }

        free(shape);
    }

    return 0;
}