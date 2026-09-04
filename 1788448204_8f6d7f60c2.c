#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define INSTANCE Singleton* getInstance()

typedef struct Singleton {
    int value;
} Singleton;

INSTANCE {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

void setValue(Singleton* s, int value) {
    s->value = value;
}

int getValue(Singleton* s) {
    return s->value;
}

// Factory Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape shape;
    void draw(void) {
        printf("Drawing Circle\n");
    }
} Circle;

typedef struct Rectangle {
    Shape shape;
    void draw(void) {
        printf("Drawing Rectangle\n");
    }
} Rectangle;

Shape* createShape(char type) {
    if (type == 'C') {
        return (Shape*)malloc(sizeof(Circle));
    } else if (type == 'R') {
        return (Shape*)malloc(sizeof(Rectangle));
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    INSTANCE;
    printf("Random Value: %d\n", getValue(instance));

    Shape* shape;
    char type = (rand() % 2 == 0) ? 'C' : 'R';
    shape = createShape(type);
    shape->draw();

    setValue(instance, 42);
    printf("Updated Value: %d\n", getValue(instance));

    free(shape);
    free(instance);

    return 0;
}