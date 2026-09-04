#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1
#define INSTANCE_ID 0

typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance[MAX_INSTANCES] = {NULL};
    if (instance[INSTANCE_ID] == NULL) {
        instance[INSTANCE_ID] = (Singleton*)malloc(sizeof(Singleton));
        instance[INSTANCE_ID]->value = rand() % 100;
    }
    return instance[INSTANCE_ID];
}

// Factory Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
    void (*draw)(void);
} Circle;

typedef struct Square {
    Shape shape;
    void (*draw)(void);
} Square;

void drawCircle(void) {
    printf("Drawing a circle\n");
}

void drawSquare(void) {
    printf("Drawing a square\n");
}

Shape* createShape(char* type) {
    if (strcmp(type, "circle") == 0) {
        Shape* circle = (Shape*)malloc(sizeof(Circle));
        circle->draw = drawCircle;
        return circle;
    } else if (strcmp(type, "square") == 0) {
        Shape* square = (Shape*)malloc(sizeof(Square));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Shape* shapes[5];
    for (int i = 0; i < 5; i++) {
        if (i % 2 == 0) {
            shapes[i] = createShape("circle");
        } else {
            shapes[i] = createShape("square");
        }
    }

    for (int i = 0; i < 5; i++) {
        shapes[i]->draw();
    }

    for (int i = 0; i < 5; i++) {
        free(shapes[i]);
    }

    return 0;
}