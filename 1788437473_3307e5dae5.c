#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int id;
} DatabaseConnection;

DatabaseConnection* getConnection() {
    static DatabaseConnection* connections[MAX_CONNECTIONS];
    static int count = 0;
    if (count < MAX_CONNECTIONS) {
        connections[count] = (DatabaseConnection*)malloc(sizeof(DatabaseConnection));
        connections[count]->id = count;
        count++;
        return connections[count - 1];
    } else {
        printf("No more connections available\n");
        return NULL;
    }
}

void releaseConnection(DatabaseConnection* conn) {
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (connections[i] == conn) {
            free(connections[i]);
            connections[i] = NULL;
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 15; i++) {
        DatabaseConnection* conn = getConnection();
        if (conn != NULL) {
            printf("Connection ID: %d\n", conn->id);
            releaseConnection(conn);
        }
    }
    return 0;
}