#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int id;
    char name[20];
} Object;

Object* objects[MAX_OBJECTS];
int object_count = 0;

Object* get_object(int id) {
    for (int i = 0; i < object_count; i++) {
        if (objects[i]->id == id) {
            return objects[i];
        }
    }
    return NULL;
}

Object* create_object(int id, char* name) {
    if (object_count >= MAX_OBJECTS) {
        printf("Maximum number of objects reached\n");
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->id = id;
    strcpy(obj->name, name);
    objects[object_count++] = obj;
    return obj;
}

// Factory Method Design Pattern
typedef Object* (*ObjectFactory)(int, char*);

Object* create_object_factory(int id, char* name) {
    return create_object(id, name);
}

int main() {
    srand(time(NULL));

    ObjectFactory factory = create_object_factory;

    Object* obj1 = factory(1, "Object1");
    Object* obj2 = factory(2, "Object2");

    printf("Object1: ID=%d, Name=%s\n", obj1->id, obj1->name);
    printf("Object2: ID=%d, Name=%s\n", obj2->id, obj2->name);

    Object* obj3 = get_object(1);
    if (obj3 != NULL) {
        printf("Found Object1: ID=%d, Name=%s\n", obj3->id, obj3->name);
    } else {
        printf("Object1 not found\n");
    }

    return 0;
}