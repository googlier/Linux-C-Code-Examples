#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Database {
    int data;
    struct Database *instance;
};

struct Database* getInstance() {
    static struct Database *instance = NULL;
    if (instance == NULL) {
        instance = (struct Database*)malloc(sizeof(struct Database));
        instance->data = 0;
    }
    return instance;
}

// Factory Pattern
struct Shape {
    void (*draw)(struct Shape*);
};

void drawCircle(struct Shape* shape) {
    printf("Drawing Circle\n");
}

void drawSquare(struct Shape* shape) {
    printf("Drawing Square\n");
}

struct Shape* createShape(char* shapeType) {
    struct Shape* shape = (struct Shape*)malloc(sizeof(struct Shape));
    if (strcmp(shapeType, "circle") == 0) {
        shape->draw = drawCircle;
    } else if (strcmp(shapeType, "square") == 0) {
        shape->draw = drawSquare;
    }
    return shape;
}

int main() {
    srand(time(0));

    struct Database* db = getInstance();
    db->data = rand() % 100;
    printf("Database data: %d\n", db->data);

    char* shapeType = (rand() % 2 == 0) ? "circle" : "square";
    struct Shape* shape = createShape(shapeType);
    shape->draw(shape);

    return 0;
}