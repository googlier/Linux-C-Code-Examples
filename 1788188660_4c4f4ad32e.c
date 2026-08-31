#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* factory_method(const char* type) {
    if (strcmp(type, "circle") == 0) {
        return (void*)malloc(sizeof(int) * 2);
    } else if (strcmp(type, "square") == 0) {
        return (void*)malloc(sizeof(int) * 2);
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));
    const char* shape_type = (rand() % 2 == 0) ? "circle" : "square";
    void* shape = factory_method(shape_type);

    if (shape != NULL) {
        if (strcmp(shape_type, "circle") == 0) {
            ((int*)shape)[0] = 5; // radius
        } else if (strcmp(shape_type, "square") == 0) {
            ((int*)shape)[0] = 4; // side length
        }

        printf("Shape: %s, Dimensions: %d\n", shape_type, ((int*)shape)[0]);
        free(shape);
    } else {
        printf("Invalid shape type\n");
    }

    return 0;
}