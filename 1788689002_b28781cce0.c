#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 10
typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} DatabaseConnection;

DatabaseConnection* getConnection() {
    static DatabaseConnection db;
    if (db.count < MAX_CONNECTIONS) {
        db.connections[db.count++] = rand() % 1000;
        return &db;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 15; i++) {
        DatabaseConnection* conn = getConnection();
        if (conn) {
            printf("Connection %d: %d\n", conn->count, conn->connections[conn->count - 1]);
        } else {
            printf("No more connections available\n");
        }
    }
    return 0;
}