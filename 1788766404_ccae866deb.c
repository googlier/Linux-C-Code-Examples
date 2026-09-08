#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 5

typedef struct DatabaseConnection {
    int id;
    struct DatabaseConnection *next;
} DatabaseConnection;

typedef struct {
    DatabaseConnection *head;
    int count;
} ConnectionPool;

ConnectionPool *pool = NULL;

DatabaseConnection *createConnection(int id) {
    DatabaseConnection *newConnection = (DatabaseConnection *)malloc(sizeof(DatabaseConnection));
    newConnection->id = id;
    newConnection->next = NULL;
    return newConnection;
}

ConnectionPool *getConnectionPool() {
    if (pool == NULL) {
        pool = (ConnectionPool *)malloc(sizeof(ConnectionPool));
        pool->head = NULL;
        pool->count = 0;
    }
    return pool;
}

DatabaseConnection *getDatabaseConnection() {
    ConnectionPool *pool = getConnectionPool();
    if (pool->count < MAX_CONNECTIONS) {
        int id = rand() % 100;
        DatabaseConnection *newConnection = createConnection(id);
        newConnection->next = pool->head;
        pool->head = newConnection;
        pool->count++;
        return newConnection;
    } else {
        return NULL;
    }
}

void releaseDatabaseConnection(DatabaseConnection *connection) {
    ConnectionPool *pool = getConnectionPool();
    if (connection != NULL) {
        connection->next = pool->head;
        pool->head = connection;
    }
}

int main() {
    srand(time(NULL));
    DatabaseConnection *conn1 = getDatabaseConnection();
    if (conn1 != NULL) {
        printf("Got connection with ID: %d\n", conn1->id);
        releaseDatabaseConnection(conn1);
    } else {
        printf("Failed to get connection\n");
    }
    return 0;
}