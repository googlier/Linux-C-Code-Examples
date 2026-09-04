#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5

typedef struct {
    int id;
} Object;

Object* objects[MAX_OBJECTS];
int object_count = 0;

Object* get_object(int id) {
    for (int i = 0; i < object_count; i++) {
        if (objects[i]->id == id) {
            return objects[i];
        }
    }
    if (object_count < MAX_OBJECTS) {
        Object* obj = (Object*)malloc(sizeof(Object));
        obj->id = id;
        objects[object_count++] = obj;
        return obj;
    }
    return NULL;
}

// Factory Design Pattern
typedef struct {
    int size;
} Shape;

Shape* create_shape(int type) {
    Shape* shape = NULL;
    switch (type) {
        case 1:
            shape = (Shape*)malloc(sizeof(Shape));
            shape->size = 10;
            break;
        case 2:
            shape = (Shape*)malloc(sizeof(Shape));
            shape->size = 20;
            break;
        default:
            break;
    }
    return shape;
}

int main() {
    srand(time(NULL));
    int object_id = rand() % 100;
    Object* obj = get_object(object_id);
    if (obj != NULL) {
        printf("Object ID: %d\n", obj->id);
    } else {
        printf("Object not found\n");
    }

    int shape_type = rand() % 3;
    Shape* shape = create_shape(shape_type);
    if (shape != NULL) {
        printf("Shape size: %d\n", shape->size);
        free(shape);
    } else {
        printf("Shape creation failed\n");
    }

    return 0;
}