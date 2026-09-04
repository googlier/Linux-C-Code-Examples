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
    static DatabaseConnection* instance = NULL;
    if (instance == NULL) {
        instance = (DatabaseConnection*)malloc(sizeof(DatabaseConnection));
        instance->count = 0;
    }
    return instance;
}

void connect_to_database(int id) {
    DatabaseConnection* db = get_database_connection();
    if (db->count < MAX_CONNECTIONS) {
        db->connections[db->count++] = id;
        printf("Connected to database with ID: %d\n", id);
    } else {
        printf("Maximum connections reached\n");
    }
}

void disconnect_from_database(int id) {
    DatabaseConnection* db = get_database_connection();
    for (int i = 0; i < db->count; i++) {
        if (db->connections[i] == id) {
            printf("Disconnected from database with ID: %d\n", id);
            db->connections[i] = db->connections[--db->count];
            return;
        }
    }
    printf("No connection found with ID: %d\n", id);
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 15; i++) {
        connect_to_database(rand() % 100);
        disconnect_from_database(rand() % 100);
    }
    return 0;
}