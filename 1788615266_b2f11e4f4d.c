#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_INSTANCES];
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instances[count].data = rand() % 100;
        count++;
    }
    return instances;
}

// Factory Pattern
typedef enum {
    TYPE_A,
    TYPE_B
} ObjectType;

typedef struct {
    void (*doSomething)(void);
} Object;

void objectA_doSomething(void) {
    printf("Object A is doing something\n");
}

void objectB_doSomething(void) {
    printf("Object B is doing something\n");
}

Object* createObject(ObjectType type) {
    Object* obj = (Object*)malloc(sizeof(Object));
    if (type == TYPE_A) {
        obj->doSomething = objectA_doSomething;
    } else if (type == TYPE_B) {
        obj->doSomething = objectB_doSomething;
    }
    return obj;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    // Factory Pattern Usage
    ObjectType type = rand() % 2 == 0 ? TYPE_A : TYPE_B;
    Object* object = createObject(type);
    object->doSomething();

    free(object);

    return 0;
}