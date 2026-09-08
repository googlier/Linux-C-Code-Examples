#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = instance;
        instance->data = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "CIRCLE") == 0) {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (strcmp(shapeType, "SQUARE") == 0) {
        Shape* square = (Shape*)malloc(sizeof(Shape));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    Singleton* singleton1 = getInstance();
    Singleton* singleton2 = getInstance();

    printf("Singleton Data: %d\n", singleton1->data);
    printf("Singleton Instance Address: %p\n", (void*)singleton1->instance);

    if (singleton1 == singleton2) {
        printf("Singletons are the same instance\n");
    } else {
        printf("Singletons are different instances\n");
    }

    // Factory Pattern Usage
    char shapeType[10];
    printf("Enter shape type (CIRCLE/SQUARE): ");
    scanf("%s", shapeType);
    Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw(shape);
    } else {
        printf("Invalid shape type\n");
    }

    return 0;
}