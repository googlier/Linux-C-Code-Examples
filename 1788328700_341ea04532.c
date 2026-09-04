#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* instance = NULL;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

Singleton* getInstance() {
    if (instance == NULL) {
        pthread_mutex_lock(&mutex);
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            if (instance != NULL) {
                instance->data = rand() % 100;
            }
        }
        pthread_mutex_unlock(&mutex);
    }
    return instance;
}

// Factory Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawRectangle() {
    printf("Drawing Rectangle\n");
}

Shape* createShape(char type) {
    if (type == 'C') {
        return (Shape*)malloc(sizeof(Shape));
        ((Shape*)malloc(sizeof(Shape)))->draw = drawCircle;
    } else if (type == 'R') {
        return (Shape*)malloc(sizeof(Shape));
        ((Shape*)malloc(sizeof(Shape)))->draw = drawRectangle;
    }
    return NULL;
}

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    Singleton* s = getInstance();
    printf("Singleton Data: %d\n", s->data);

    // Factory Pattern Usage
    char shapeType = 'C'; // Change this to 'R' to draw a rectangle
    Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        free(shape);
    }

    return 0;
}