#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct Database {
    int connection_id;
    int in_use;
} Database;

Database* get_database_connection() {
    static Database connections[MAX_CONNECTIONS];
    static int next_id = 0;

    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (connections[i].in_use == 0) {
            connections[i].connection_id = next_id;
            connections[i].in_use = 1;
            next_id = (next_id + 1) % MAX_CONNECTIONS;
            return &connections[i];
        }
    }

    return NULL;
}

void release_database_connection(Database* connection) {
    connection->in_use = 0;
}

int main() {
    srand(time(NULL));

    Database* conn = get_database_connection();
    if (conn == NULL) {
        printf("No available database connections\n");
        return 1;
    }

    printf("Using database connection ID: %d\n", conn->connection_id);

    // Simulate some database operations
    sleep(rand() % 5 + 1);

    release_database_connection(conn);

    return 0;
}