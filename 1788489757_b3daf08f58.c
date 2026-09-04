#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % MAX;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    void draw() {
        printf("Drawing a circle\n");
    }
} Circle;

typedef struct Square {
    void draw() {
        printf("Drawing a square\n");
    }
} Square;

Shape* createShape(char *shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        return (Shape*)malloc(sizeof(Circle));
    } else if (strcmp(shapeType, "square") == 0) {
        return (Shape*)malloc(sizeof(Square));
    } else {
        return NULL;
    }
}

int main() {
    srand(time(0));

    Singleton *singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    char shapeType[10];
    printf("Enter shape type (circle/square): ");
    scanf("%s", shapeType);

    Shape *shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
    } else {
        printf("Invalid shape type\n");
    }

    free(singleton);
    free(shape);

    return 0;
}