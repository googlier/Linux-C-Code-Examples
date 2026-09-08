#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_INSTANCES];
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instances[count].data = rand() % 100;
        count++;
        return &instances[0];
    }
    return NULL;
}

// Strategy design pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void printNumber(int num) {
    printf("Number: %d\n", num);
}

void printSquare(int num) {
    printf("Square: %d\n", num * num);
}

Strategy strategies[] = {
    {printNumber},
    {printSquare}
};

// Factory design pattern
typedef struct {
    Strategy strategy;
} Context;

Context* createContext(int choice) {
    Context* context = (Context*)malloc(sizeof(Context));
    context->strategy = strategies[choice];
    return context;
}

// Command design pattern
typedef struct {
    void (*execute)(Context*);
} Command;

void executeCommand(Command* command, Context* context) {
    command->execute(context);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    if (singleton != NULL) {
        printf("Singleton Data: %d\n", singleton->data);
    } else {
        printf("Singleton instance already created\n");
    }

    int choice = rand() % 2;
    Context* context = createContext(choice);
    Command command = {executeCommand};
    command.execute = &context->strategy.execute;
    executeCommand(&command, context);

    free(context);

    return 0;
}