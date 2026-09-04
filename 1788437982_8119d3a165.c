#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern to ensure only one instance of a resource
typedef struct Resource {
    int value;
} Resource;

static Resource* instance = NULL;

Resource* getInstance() {
    if (instance == NULL) {
        instance = (Resource*)malloc(sizeof(Resource));
        if (instance != NULL) {
            instance->value = rand() % 100;
        }
    }
    return instance;
}

// Factory design pattern to create objects
typedef struct Shape {
    void (*draw)();
} Shape;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* createShape(char* type) {
    if (strcmp(type, "circle") == 0) {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (strcmp(type, "square") == 0) {
        Shape* square = (Shape*)malloc(sizeof(Shape));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton usage
    Resource* res = getInstance();
    printf("Resource Value: %d\n", res->value);

    // Factory usage
    char shapeType[10];
    printf("Enter shape type (circle/square): ");
    scanf("%s", shapeType);
    Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
    } else {
        printf("Invalid shape type\n");
    }

    return 0;
}