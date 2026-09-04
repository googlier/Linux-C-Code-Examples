#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int id;
    char* name;
} Service;

Service* serviceInstance[MAX_INSTANCES] = {NULL};
int instanceCount = 0;

Service* getService(int id, const char* name) {
    if (instanceCount >= MAX_INSTANCES) {
        printf("Too many instances\n");
        return NULL;
    }
    serviceInstance[instanceCount] = (Service*)malloc(sizeof(Service));
    serviceInstance[instanceCount]->id = id;
    serviceInstance[instanceCount]->name = strdup(name);
    instanceCount++;
    return serviceInstance[instanceCount-1];
}

void freeServices() {
    for (int i = 0; i < instanceCount; i++) {
        free(serviceInstance[i]->name);
        free(serviceInstance[i]);
    }
    instanceCount = 0;
}

// Command Pattern
typedef struct Command Command;
typedef struct {
    Command* next;
    void (*execute)(void);
} Command;

void executeCommand(Command* command) {
    if (command) {
        command->execute();
        if (command->next) {
            executeCommand(command->next);
        }
    }
}

// Concrete Command
void printService() {
    if (instanceCount > 0) {
        printf("Service ID: %d, Name: %s\n", serviceInstance[0]->id, serviceInstance[0]->name);
    } else {
        printf("No service available\n");
    }
}

Command* createCommand() {
    Command* command = (Command*)malloc(sizeof(Command));
    command->next = NULL;
    command->execute = printService;
    return command;
}

void freeCommand(Command* command) {
    if (command) {
        freeCommand(command->next);
        free(command);
    }
}

int main() {
    getService(1, "Database");
    getService(2, "Cache");
    
    Command* command = createCommand();
    command->next = createCommand();
    executeCommand(command);
    
    freeCommand(command);
    freeServices();
    return 0;
}