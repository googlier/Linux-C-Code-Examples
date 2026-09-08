#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int id;
    int data;
} Object;

Object* ObjectFactory(int id, int data) {
    static Object objects[MAX_OBJECTS];
    static int object_count = 0;
    
    if (object_count >= MAX_OBJECTS) {
        printf("Cannot create more objects\n");
        return NULL;
    }
    
    objects[object_count].id = id;
    objects[object_count].data = data;
    return &objects[object_count++];
}

void ObjectDestroy(Object* obj) {
    // No actual destruction needed for this simple example
}

int main() {
    srand(time(NULL));
    
    Object* obj1 = ObjectFactory(1, rand() % 100);
    Object* obj2 = ObjectFactory(2, rand() % 100);
    
    if (obj1 && obj2) {
        printf("Object 1 ID: %d, Data: %d\n", obj1->id, obj1->data);
        printf("Object 2 ID: %d, Data: %d\n", obj2->id, obj2->data);
        
        ObjectDestroy(obj1);
        ObjectDestroy(obj2);
    }
    
    return 0;
}