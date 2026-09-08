#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* getConnectionManager() {
    static ConnectionManager instance;
    static int initialized = 0;

    if (!initialized) {
        instance.count = 0;
        initialized = 1;
    }

    return &instance;
}

int addConnection(int conn) {
    ConnectionManager* manager = getConnectionManager();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count] = conn;
        manager->count++;
        return 1;
    }
    return 0;
}

// Factory Method Design Pattern
typedef struct {
    void (*execute)(int);
} Command;

typedef struct {
    int id;
    Command* command;
} CommandFactory;

void commandExecute(Command* cmd) {
    cmd->execute(cmd->id);
}

Command* createCommand(int id) {
    Command* cmd = (Command*)malloc(sizeof(Command));
    cmd->id = id;
    cmd->execute = commandExecute;
    return cmd;
}

// Problem: Implement a simple command system where commands are created and executed using a factory method
int main() {
    srand(time(NULL));

    Command* commands[10];
    for (int i = 0; i < 10; i++) {
        int conn = rand() % 100;
        if (addConnection(conn)) {
            commands[i] = createCommand(conn);
        } else {
            printf("Connection limit reached\n");
            break;
        }
    }

    for (int i = 0; i < 10; i++) {
        if (commands[i] != NULL) {
            commands[i]->execute(commands[i]->id);
        }
    }

    for (int i = 0; i < 10; i++) {
        if (commands[i] != NULL) {
            free(commands[i]);
        }
    }

    return 0;
}