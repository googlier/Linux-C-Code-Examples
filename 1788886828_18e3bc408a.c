#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} DatabaseConnection;

DatabaseConnection* get_database_connection() {
    static DatabaseConnection instance;
    static int initialized = 0;

    if (!initialized) {
        instance.count = 0;
        initialized = 1;
    }

    return &instance;
}

int connect_to_database(int connection_id) {
    DatabaseConnection* db_connection = get_database_connection();

    if (db_connection->count >= MAX_CONNECTIONS) {
        printf("Connection limit reached!\n");
        return -1;
    }

    db_connection->connections[db_connection->count++] = connection_id;
    printf("Connected to database with ID: %d\n", connection_id);
    return 0;
}

int main() {
    srand(time(0));

    for (int i = 0; i < 15; i++) {
        connect_to_database(rand() % 100);
    }

    return 0;
}