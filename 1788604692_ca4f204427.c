#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    int data;
    struct Database *instance;
};

struct Database* getInstance() {
    static struct Database* instance = NULL;
    if (instance == NULL) {
        instance = (struct Database*)malloc(sizeof(struct Database));
        if (instance != NULL) {
            instance->data = rand() % 100;
            instance->instance = instance;
        }
    }
    return instance;
}

// Factory Method Design Pattern
struct Shape {
    void (*draw)(struct Shape*);
};

void drawCircle(struct Shape* shape) {
    printf("Drawing Circle\n");
}

void drawSquare(struct Shape* shape) {
    printf("Drawing Square\n");
}

struct Shape* createShape(char type) {
    struct Shape* shape = (struct Shape*)malloc(sizeof(struct Shape));
    if (type == 'C') {
        shape->draw = drawCircle;
    } else if (type == 'S') {
        shape->draw = drawSquare;
    }
    return shape;
}

int main() {
    srand(time(NULL));

    struct Database* db = getInstance();
    printf("Database data: %d\n", db->data);

    char shapeType = rand() % 2 == 0 ? 'C' : 'S';
    struct Shape* shape = createShape(shapeType);
    shape->draw(shape);

    free(shape);
    return 0;
}