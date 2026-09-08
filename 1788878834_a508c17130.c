#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing Circle\n");
}

void drawRectangle(void) {
    printf("Drawing Rectangle\n");
}

Shape* createShape(char type) {
    if (type == 'C') {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
        return shape;
    } else if (type == 'R') {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawRectangle;
        return shape;
    }
    return NULL;
}

// Singleton Design Pattern
typedef struct Database {
    char* connection;
    struct Database* instance;
} Database;

Database* getDatabaseInstance(char* conn) {
    static Database* instance = NULL;
    if (instance == NULL) {
        instance = (Database*)malloc(sizeof(Database));
        instance->connection = conn;
        instance->instance = instance;
    }
    return instance;
}

// Command Design Pattern
typedef struct Command {
    void (*execute)(void);
} Command;

void runCommand(Command* command) {
    if (command != NULL) {
        command->execute();
    }
}

void databaseCommand(void) {
    Database* db = getDatabaseInstance("mysql://user:password@localhost/db");
    printf("Executing command on database: %s\n", db->connection);
}

int main(void) {
    srand(time(NULL));
    char shapeType = (rand() % 2) ? 'C' : 'R';
    Shape* shape = createShape(shapeType);
    shape->draw();

    Command command = {databaseCommand};
    runCommand(&command);

    return 0;
}