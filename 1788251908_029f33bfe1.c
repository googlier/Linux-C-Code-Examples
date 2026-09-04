#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int data;
    struct Singleton *instance;
};

struct Singleton* getInstance(int data) {
    static struct Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Factory Pattern
struct Shape {
    void (*draw)(void);
};

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawRectangle(void) {
    printf("Drawing Rectangle\n");
}

struct Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "Circle") == 0) {
        return (struct Shape*)drawCircle;
    } else if (strcmp(shapeType, "Rectangle") == 0) {
        return (struct Shape*)drawRectangle;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100;
    struct Singleton* singleton = getInstance(randomNumber);
    printf("Singleton data: %d\n", singleton->data);

    char* shapeType = (rand() % 2 == 0) ? "Circle" : "Rectangle";
    struct Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        ((void(*)())shape)();
    }

    return 0;
}