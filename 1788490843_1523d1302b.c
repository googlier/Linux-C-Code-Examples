#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct DatabaseConnection {
    int id;
} DatabaseConnection;

DatabaseConnection *connections[MAX_CONNECTIONS];
int connection_count = 0;

DatabaseConnection* get_database_connection() {
    if (connection_count >= MAX_CONNECTIONS) {
        printf("No available connections\n");
        return NULL;
    }
    DatabaseConnection *conn = (DatabaseConnection*)malloc(sizeof(DatabaseConnection));
    conn->id = connection_count;
    connections[connection_count++] = conn;
    return conn;
}

// Problem: Implement a function to simulate fetching data from a database
// The function should use a singleton pattern to manage database connections
// and should handle cases where no connections are available

int fetch_data(int data_id) {
    DatabaseConnection *conn = get_database_connection();
    if (conn == NULL) {
        return -1;
    }
    // Simulate data fetching
    printf("Fetching data with id %d using connection %d\n", data_id, conn->id);
    free(conn);
    return 0;
}

int main() {
    srand(time(NULL));
    int data_ids[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
    for (int i = 0; i < 12; i++) {
        int result = fetch_data(data_ids[i]);
        if (result == -1) {
            printf("Failed to fetch data with id %d\n", data_ids[i]);
        }
    }
    return 0;
}