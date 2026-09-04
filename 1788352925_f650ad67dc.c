#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* GetConnectionManager() {
    static ConnectionManager instance;
    return &instance;
}

int GetConnection(ConnectionManager* cm) {
    if (cm->count < MAX_CONNECTIONS) {
        cm->connections[cm->count++] = rand() % 100;
        return cm->connections[cm->count - 1];
    } else {
        printf("Connection limit reached!\n");
        return -1;
    }
}

void FreeConnection(ConnectionManager* cm, int conn) {
    for (int i = 0; i < cm->count; i++) {
        if (cm->connections[i] == conn) {
            for (int j = i; j < cm->count - 1; j++) {
                cm->connections[j] = cm->connections[j + 1];
            }
            cm->count--;
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    ConnectionManager* cm = GetConnectionManager();

    int conn1 = GetConnection(cm);
    int conn2 = GetConnection(cm);

    printf("Connection 1: %d\n", conn1);
    printf("Connection 2: %d\n", conn2);

    FreeConnection(cm, conn1);
    FreeConnection(cm, conn2);

    printf("Connections freed\n");

    return 0;
}