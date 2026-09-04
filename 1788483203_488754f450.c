#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int id;
    char* name;
} Object;

Object* objects[MAX_OBJECTS];
int object_count = 0;

Object* getObject(int id) {
    for (int i = 0; i < object_count; i++) {
        if (objects[i]->id == id) {
            return objects[i];
        }
    }
    return NULL;
}

Object* createObject(int id, char* name) {
    if (object_count >= MAX_OBJECTS) {
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->id = id;
    obj->name = (char*)malloc(strlen(name) + 1);
    strcpy(obj->name, name);
    objects[object_count++] = obj;
    return obj;
}

void destroyObject(Object* obj) {
    for (int i = 0; i < object_count; i++) {
        if (objects[i] == obj) {
            free(objects[i]->name);
            free(objects[i]);
            objects[i] = objects[object_count - 1];
            object_count--;
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    // Create random objects
    for (int i = 0; i < 5; i++) {
        char name[20];
        sprintf(name, "Object%d", rand() % 100);
        Object* obj = createObject(i, name);
        if (obj != NULL) {
            printf("Created: ID=%d, Name=%s\n", obj->id, obj->name);
        } else {
            printf("Failed to create object\n");
        }
    }

    // Get and print random object
    int id = rand() % object_count;
    Object* obj = getObject(id);
    if (obj != NULL) {
        printf("Found: ID=%d, Name=%s\n", obj->id, obj->name);
    } else {
        printf("Object not found\n");
    }

    // Destroy all objects
    while (object_count > 0) {
        Object* obj = objects[--object_count];
        destroyObject(obj);
    }

    return 0;
}