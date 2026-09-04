#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Pattern
typedef struct Shape {
    void (*draw)();
} Shape;

void drawCircle() {
    printf("Drawing a Circle\n");
}

void drawSquare() {
    printf("Drawing a Square\n");
}

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (strcmp(shapeType, "square") == 0) {
        Shape* square = (Shape*)malloc(sizeof(Shape));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

// Singleton Pattern
typedef struct Database {
    void (*connect)();
    void (*disconnect)();
    static struct Database* instance;
} Database;

Database* Database::instance = NULL;

void connectDatabase() {
    printf("Connecting to the database\n");
}

void disconnectDatabase() {
    printf("Disconnecting from the database\n");
}

Database* getDatabaseInstance() {
    if (Database::instance == NULL) {
        Database::instance = (Database*)malloc(sizeof(Database));
        Database::instance->connect = connectDatabase;
        Database::instance->disconnect = disconnectDatabase;
    }
    return Database::instance;
}

int main() {
    srand(time(NULL));

    char shapeType[10];
    int choice = rand() % 2;

    if (choice == 0) {
        strcpy(shapeType, "circle");
    } else {
        strcpy(shapeType, "square");
    }

    Shape* shape = createShape(shapeType);
    shape->draw();
    free(shape);

    Database* db = getDatabaseInstance();
    db->connect();
    db->disconnect();
    free(db);

    return 0;
}