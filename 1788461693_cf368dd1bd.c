#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    int data;
    struct Database *instance;
};

struct Database* getDatabase() {
    static struct Database db;
    if (db.instance == NULL) {
        db.instance = &db;
        db.data = rand() % 100;
    }
    return db.instance;
}

// Factory Design Pattern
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
    struct Shape* shape;
    if (type == 'C') {
        shape = malloc(sizeof(struct Shape));
        shape->draw = drawCircle;
    } else if (type == 'S') {
        shape = malloc(sizeof(struct Shape));
        shape->draw = drawSquare;
    }
    return shape;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    struct Database* db1 = getDatabase();
    struct Database* db2 = getDatabase();
    printf("Database Data: %d\n", db1->data);
    printf("Database Instance Address: %p\n", db1);
    printf("Database Instance Address: %p\n", db2);

    // Factory Pattern Usage
    char shapeType = 'C' + rand() % 2;
    struct Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw(shape);
        free(shape);
    }

    return 0;
}