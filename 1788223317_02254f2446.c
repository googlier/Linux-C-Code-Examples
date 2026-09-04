#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int id;
    char* url;
} DatabaseConnection;

DatabaseConnection* connectionPool[MAX_CONNECTIONS];
int poolSize = 0;

DatabaseConnection* getConnection() {
    if (poolSize == 0) {
        return NULL;
    }
    int index = rand() % poolSize;
    DatabaseConnection* conn = connectionPool[index];
    connectionPool[index] = connectionPool[poolSize - 1];
    poolSize--;
    return conn;
}

void releaseConnection(DatabaseConnection* conn) {
    connectionPool[poolSize++] = conn;
}

void initializePool() {
    srand(time(NULL));
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        connectionPool[i] = (DatabaseConnection*)malloc(sizeof(DatabaseConnection));
        connectionPool[i]->id = i;
        connectionPool[i]->url = (char*)malloc(50 * sizeof(char));
        snprintf(connectionPool[i]->url, 50, "db%d.example.com", i);
    }
}

void cleanupPool() {
    for (int i = 0; i < poolSize; i++) {
        free(connectionPool[i]->url);
        free(connectionPool[i]);
    }
}

int main() {
    initializePool();
    DatabaseConnection* conn = getConnection();
    if (conn != NULL) {
        printf("Connection ID: %d, URL: %s\n", conn->id, conn->url);
        releaseConnection(conn);
    } else {
        printf("No available connections\n");
    }
    cleanupPool();
    return 0;
}