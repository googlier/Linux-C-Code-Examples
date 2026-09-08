#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* factory(const char* type) {
    if (strcmp(type, "circle") == 0) {
        return malloc(sizeof(int));
    } else if (strcmp(type, "square") == 0) {
        return malloc(sizeof(int));
    }
    return NULL;
}

void* create_circle(void) {
    return factory("circle");
}

void* create_square(void) {
    return factory("square");
}

void destroy(void* object) {
    free(object);
}

int main() {
    srand(time(NULL));
    const char* shapes[] = {"circle", "square"};
    int count = sizeof(shapes) / sizeof(shapes[0]);
    int choice = rand() % count;

    void* object = choice == 0 ? create_circle() : create_square();
    destroy(object);

    return 0;
}