#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    int data;
    struct Database *instance;
};

struct Database* getDatabaseInstance() {
    static struct Database *db = NULL;
    if (db == NULL) {
        db = (struct Database*)malloc(sizeof(struct Database));
        db->data = 0;
    }
    return db;
}

// Factory Design Pattern
struct Shape {
    void (*draw)(struct Shape*);
};

void drawCircle(struct Shape *shape) {
    printf("Drawing Circle\n");
}

void drawSquare(struct Shape *shape) {
    printf("Drawing Square\n");
}

struct Shape* createShape(char *type) {
    if (strcmp(type, "circle") == 0) {
        struct Shape *shape = (struct Shape*)malloc(sizeof(struct Shape));
        shape->draw = drawCircle;
        return shape;
    } else if (strcmp(type, "square") == 0) {
        struct Shape *shape = (struct Shape*)malloc(sizeof(struct Shape));
        shape->draw = drawSquare;
        return shape;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Using Singleton Pattern
    struct Database *db = getDatabaseInstance();
    db->data = rand() % 100;
    printf("Database data: %d\n", db->data);

    // Using Factory Pattern
    char *shapeType = (rand() % 2 == 0) ? "circle" : "square";
    struct Shape *shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw(shape);
        free(shape);
    }

    return 0;
}