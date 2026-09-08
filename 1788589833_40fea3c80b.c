#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_INSTANCES];
    static int instanceCount = 0;

    if (instanceCount >= MAX_INSTANCES) {
        return NULL;
    }

    return &instances[instanceCount++];
}

// Factory Design Pattern
typedef struct {
    void (*operation)();
} Shape;

void drawCircle() {
    printf("Drawing Circle\n");
}

void drawSquare() {
    printf("Drawing Square\n");
}

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->operation = drawCircle;
        return shape;
    } else if (strcmp(shapeType, "square") == 0) {
        Shape* shape = (Shape*)malloc(sizeof(Shape));
        shape->operation = drawSquare;
        return shape;
    }
    return NULL;
}

// Command Design Pattern
typedef struct {
    void (*execute)();
} Command;

void executeCommand(Command* command) {
    if (command) {
        command->execute();
    }
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* instance = getInstance();
    if (instance) {
        instance->data = rand() % 100;
        printf("Singleton Data: %d\n", instance->data);
    } else {
        printf("Singleton instance creation failed\n");
    }

    // Factory Pattern Usage
    char shapeType[10];
    sprintf(shapeType, "%s", (rand() % 2 == 0) ? "circle" : "square");
    Shape* shape = createShape(shapeType);
    if (shape) {
        shape->operation();
        free(shape);
    } else {
        printf("Shape creation failed\n");
    }

    // Command Pattern Usage
    Command command = {executeCommand};
    command.execute = (void (*)())shape->operation;
    executeCommand(&command);

    return 0;
}