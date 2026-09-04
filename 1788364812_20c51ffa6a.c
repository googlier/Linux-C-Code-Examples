#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory pattern structure and methods
typedef struct {
    void (*create_object)();
} Factory;

void create_rectangle_object() {
    printf("Creating rectangle object\n");
}

void create_circle_object() {
    printf("Creating circle object\n");
}

Factory rectangle_factory = {create_rectangle_object};
Factory circle_factory = {create_circle_object};

Factory* get_factory(char* object_type) {
    if (strcmp(object_type, "rectangle") == 0) {
        return &rectangle_factory;
    } else if (strcmp(object_type, "circle") == 0) {
        return &circle_factory;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    char* object_type = (rand() % 2 == 0) ? "rectangle" : "circle";
    Factory* factory = get_factory(object_type);
    if (factory != NULL) {
        factory->create_object();
    }
    return 0;
}