#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager *manager = NULL;

ConnectionManager* getConnectionManager() {
    if (manager == NULL) {
        manager = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        manager->count = 0;
    }
    return manager;
}

int getNewConnection() {
    ConnectionManager *mgr = getConnectionManager();
    if (mgr->count < MAX_CONNECTIONS) {
        mgr->connections[mgr->count] = rand() % 100;
        return mgr->connections[mgr->count++];
    }
    return -1;
}

void releaseConnection(int connection) {
    ConnectionManager *mgr = getConnectionManager();
    for (int i = 0; i < mgr->count; i++) {
        if (mgr->connections[i] == connection) {
            mgr->connections[i] = mgr->connections[--mgr->count];
            return;
        }
    }
}

// Main function to demonstrate the usage
int main() {
    srand(time(NULL));
    int conn1 = getNewConnection();
    int conn2 = getNewConnection();
    int conn3 = getNewConnection();
    int conn4 = getNewConnection();
    int conn5 = getNewConnection();
    int conn6 = getNewConnection();

    printf("Connections: %d, %d, %d, %d, %d, %d\n", conn1, conn2, conn3, conn4, conn5, conn6);

    releaseConnection(conn3);
    releaseConnection(conn5);

    int conn7 = getNewConnection();
    int conn8 = getNewConnection();

    printf("New Connections: %d, %d\n", conn7, conn8);

    return 0;
}