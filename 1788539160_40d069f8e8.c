#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SingletonClass static struct SingletonClassStruct *Instance()
#define SingletonMethod static struct SingletonClassStruct *GetInstance()
#define SingletonDestructor static void DestroyInstance()

struct SingletonClassStruct {
    int data;
};

SingletonMethod {
    static struct SingletonClassStruct *instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(struct SingletonClassStruct));
        instance->data = rand() % 100;
    }
    return instance;
}

SingletonDestructor {
    struct SingletonClassStruct *instance = Instance();
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Factory Pattern
struct Shape {
    void (*draw)(void);
};

void CircleDraw() {
    printf("Drawing Circle\n");
}

void SquareDraw() {
    printf("Drawing Square\n");
}

struct Shape *CreateShape(char *shapeType) {
    if (shapeType == NULL) {
        return NULL;
    }
    if (strcmp(shapeType, "CIRCLE") == 0) {
        struct Shape *circle = malloc(sizeof(struct Shape));
        circle->draw = CircleDraw;
        return circle;
    } else if (strcmp(shapeType, "SQUARE") == 0) {
        struct Shape *square = malloc(sizeof(struct Shape));
        square->draw = SquareDraw;
        return square;
    }
    return NULL;
}

void DestroyShape(struct Shape *shape) {
    if (shape != NULL) {
        free(shape);
    }
}

int main() {
    srand(time(NULL));
    struct SingletonClassStruct *singleton = Instance();
    printf("Singleton Data: %d\n", singleton->data);

    struct Shape *shape = CreateShape(rand() % 2 == 0 ? "CIRCLE" : "SQUARE");
    if (shape != NULL) {
        shape->draw();
        DestroyShape(shape);
    }

    DestroyInstance();
    return 0;
}