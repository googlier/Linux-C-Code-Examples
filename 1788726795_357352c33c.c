#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int type;
} Shape;

Shape* createShape(int type) {
    Shape* shape = (Shape*)malloc(sizeof(Shape));
    shape->type = type;
    return shape;
}

// Command Design Pattern
typedef struct {
    void (*execute)(void);
} Command;

void executeShape(Shape* shape) {
    printf("Executing shape of type %d\n", shape->type);
}

Command* createCommand(Shape* shape) {
    Command* command = (Command*)malloc(sizeof(Command));
    command->execute = (void*)executeShape;
    return command;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    Shape* shape = createShape(rand() % 3 + 1);
    Command* command = createCommand(shape);

    command->execute();

    free(shape);
    free(command);

    return 0;
}