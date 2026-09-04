#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    Shape base;
} Circle;

typedef struct Square {
    Shape base;
} Square;

void drawCircle(void) {
    printf("Drawing a Circle\n");
}

void drawSquare(void) {
    printf("Drawing a Square\n");
}

Shape* createShape(int type) {
    Shape* shape = NULL;
    if (type == 1) {
        shape = (Shape*)malloc(sizeof(Circle));
        ((Circle*)shape)->base.draw = drawCircle;
    } else if (type == 2) {
        shape = (Shape*)malloc(sizeof(Square));
        ((Square*)shape)->base.draw = drawSquare;
    }
    return shape;
}

// Command Design Pattern
typedef struct Command {
    void (*execute)(void);
} Command;

typedef struct DrawCommand {
    Shape* shape;
} DrawCommand;

void executeCommand(Command* cmd) {
    if (cmd != NULL) {
        cmd->execute();
    }
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    Singleton* singletonInstance = getInstance(randomValue);
    printf("Singleton value: %d\n", singletonInstance->value);

    int shapeType = rand() % 2 + 1;
    Shape* shape = createShape(shapeType);
    Command* command = (Command*)malloc(sizeof(DrawCommand));
    ((DrawCommand*)command)->shape = shape;
    ((DrawCommand*)command)->shape->base.draw = drawCircle;

    executeCommand(command);

    free(singletonInstance);
    free(shape);
    free(command);

    return 0;
}