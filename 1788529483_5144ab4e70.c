#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int value;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            return NULL;
        }
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Pattern
struct Shape {
    void (*draw)(void);
};

void drawCircle() {
    printf("Drawing a Circle\n");
}

void drawSquare() {
    printf("Drawing a Square\n");
}

struct Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        struct Shape* circle = (struct Shape*)malloc(sizeof(struct Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (strcmp(shapeType, "square") == 0) {
        struct Shape* square = (struct Shape*)malloc(sizeof(struct Shape));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    struct Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    char* shapeType = "circle";
    if (rand() % 2 == 0) {
        shapeType = "square";
    }

    struct Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    return 0;
}