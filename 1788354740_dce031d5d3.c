#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10
typedef struct {
    int connection[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* getConnectionManager() {
    static ConnectionManager manager = {0};
    return &manager;
}

int getNewConnection() {
    ConnectionManager* manager = getConnectionManager();
    if (manager->count >= MAX_CONNECTIONS) {
        return -1; // No more connections available
    }
    return manager->connection[manager->count++] = rand() % 1000;
}

// Factory Method Design Pattern
typedef void (*Action)(int);

void connect(int connection) {
    printf("Connecting to %d\n", connection);
}

void disconnect(int connection) {
    printf("Disconnecting from %d\n", connection);
}

Action getAction(int type) {
    if (type == 1) {
        return connect;
    } else if (type == 2) {
        return disconnect;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    int actions[] = {1, 2, 1, 2, 1};
    int numActions = sizeof(actions) / sizeof(actions[0]);

    for (int i = 0; i < numActions; i++) {
        Action action = getAction(actions[i]);
        if (actions[i] == 1) {
            int connection = getNewConnection();
            if (connection != -1) {
                action(connection);
            } else {
                printf("Failed to connect\n");
            }
        } else {
            action(rand() % MAX_CONNECTIONS);
        }
    }

    return 0;
}