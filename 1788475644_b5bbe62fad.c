#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* create_object(const char* type) {
    if (strcmp(type, "Circle") == 0) {
        return malloc(sizeof(int));
    } else if (strcmp(type, "Square") == 0) {
        return malloc(sizeof(int));
    } else {
        return NULL;
    }
}

void destroy_object(void* obj) {
    free(obj);
}

int main() {
    srand(time(NULL));

    const char* shapes[] = {"Circle", "Square"};
    int num_shapes = sizeof(shapes) / sizeof(shapes[0]);

    for (int i = 0; i < 5; i++) {
        int index = rand() % num_shapes;
        void* obj = create_object(shapes[index]);
        if (obj != NULL) {
            printf("Created %s\n", shapes[index]);
            destroy_object(obj);
            printf("Destroyed %s\n", shapes[index]);
        } else {
            printf("Failed to create %s\n", shapes[index]);
        }
    }

    return 0;
}