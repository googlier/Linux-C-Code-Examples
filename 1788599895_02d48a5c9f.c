#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* factory(const char* type) {
    if (strcmp(type, "circle") == 0) {
        return (void*)malloc(sizeof(int) * 2);
    } else if (strcmp(type, "square") == 0) {
        return (void*)malloc(sizeof(int) * 2);
    }
    return NULL;
}

void draw(void* shape, int size) {
    if (shape == NULL) return;

    int* dimensions = (int*)shape;
    dimensions[0] = size;
    dimensions[1] = size;

    if (strcmp("circle", "circle") == 0) {
        printf("Drawing Circle with size %d\n", size);
    } else if (strcmp("square", "square") == 0) {
        printf("Drawing Square with size %d\n", size);
    }
}

void destroy(void* shape) {
    if (shape != NULL) {
        free(shape);
    }
}

int main() {
    srand(time(NULL));

    const char* shapes[] = {"circle", "square"};
    int num_shapes = sizeof(shapes) / sizeof(shapes[0]);

    int total_shapes = rand() % 10 + 1;

    for (int i = 0; i < total_shapes; i++) {
        void* shape = factory(shapes[rand() % num_shapes]);
        int size = rand() % 10 + 1;
        draw(shape, size);
        destroy(shape);
    }

    return 0;
}