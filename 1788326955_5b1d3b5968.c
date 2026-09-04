#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Factory pattern
typedef struct Shape {
    void (*draw)(struct Shape*);
} Shape;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawRectangle() {
    printf("Drawing Rectangle\n");
}

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawCircle;
        return shape;
    } else if (strcmp(shapeType, "rectangle") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->draw = drawRectangle;
        return shape;
    } else {
        return NULL;
    }
}

// Singleton pattern
typedef struct Database {
    char* connection;
    struct Database* instance;
} Database;

Database* getDatabaseInstance(char* connectionString) {
    static Database* instance = NULL;
    if (instance == NULL) {
        instance = (Database*)malloc(sizeof(Database));
        instance->connection = strdup(connectionString);
        instance->instance = instance;
    }
    return instance;
}

// Strategy pattern
typedef struct Strategy {
    void (*execute)(struct Strategy*);
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy* createStrategy(char* strategyType) {
    if (strcmp(strategyType, "A") == 0) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyA;
        return strategy;
    } else if (strcmp(strategyType, "B") == 0) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyB;
        return strategy;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));

    // Factory pattern
    char shapeType[10];
    sprintf(shapeType, "%s", rand() % 2 == 0 ? "circle" : "rectangle");
    Shape* shape = createShape(shapeType);
    shape->draw();

    // Singleton pattern
    Database* db = getDatabaseInstance("connection_string");
    printf("Database connection: %s\n", db->connection);

    // Strategy pattern
    char strategyType[10];
    sprintf(strategyType, "%s", rand() % 2 == 0 ? "A" : "B");
    Strategy* strategy = createStrategy(strategyType);
    strategy->execute();

    return 0;
}