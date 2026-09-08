#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Pattern
typedef enum { TYPE_A, TYPE_B } ObjectType;

typedef struct {
    void (*method)(void);
} Object;

Object* createObject(ObjectType type) {
    if (type == TYPE_A) {
        Object* obj = malloc(sizeof(Object));
        obj->method = (void (*)(void))printf("Object A\n");
        return obj;
    } else {
        Object* obj = malloc(sizeof(Object));
        obj->method = (void (*)(void))printf("Object B\n");
        return obj;
    }
}

int main() {
    srand(time(NULL));

    // Singleton Pattern
    Singleton* singleton = getInstance();
    singleton->data = rand() % 100;
    printf("Singleton Data: %d\n", singleton->data);

    // Factory Pattern
    ObjectType type = rand() % 2 == 0 ? TYPE_A : TYPE_B;
    Object* obj = createObject(type);
    obj->method();

    free(obj);

    return 0;
}