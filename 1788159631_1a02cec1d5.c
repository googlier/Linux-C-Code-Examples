#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} DatabaseConnection;

DatabaseConnection* db_connection;

DatabaseConnection* get_db_connection() {
    if (db_connection == NULL) {
        db_connection = (DatabaseConnection*)malloc(sizeof(DatabaseConnection));
        db_connection->count = 0;
    }
    return db_connection;
}

int add_connection(int id) {
    DatabaseConnection* db = get_db_connection();
    if (db->count < MAX_CONNECTIONS) {
        db->connections[db->count++] = id;
        return 1;
    }
    return 0;
}

int remove_connection(int id) {
    DatabaseConnection* db = get_db_connection();
    for (int i = 0; i < db->count; i++) {
        if (db->connections[i] == id) {
            for (int j = i; j < db->count - 1; j++) {
                db->connections[j] = db->connections[j + 1];
            }
            db->count--;
            return 1;
        }
    }
    return 0;
}

int is_connected(int id) {
    DatabaseConnection* db = get_db_connection();
    for (int i = 0; i < db->count; i++) {
        if (db->connections[i] == id) {
            return 1;
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));
    int ids[5] = {1, 2, 3, 4, 5};
    for (int i = 0; i < 5; i++) {
        if (add_connection(ids[i])) {
            printf("Connection %d added\n", ids[i]);
        } else {
            printf("Connection %d failed to add\n", ids[i]);
        }
    }

    for (int i = 0; i < 5; i++) {
        if (is_connected(ids[i])) {
            printf("Connection %d is connected\n", ids[i]);
        } else {
            printf("Connection %d is not connected\n", ids[i]);
        }
    }

    for (int i = 0; i < 5; i++) {
        if (remove_connection(ids[i])) {
            printf("Connection %d removed\n", ids[i]);
        } else {
            printf("Connection %d failed to remove\n", ids[i]);
        }
    }

    return 0;
}