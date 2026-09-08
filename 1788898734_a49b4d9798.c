#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} DatabaseConnection;

DatabaseConnection* DatabaseConnection_getInstance() {
    static DatabaseConnection instance = { .count = 0 };
    return &instance;
}

void DatabaseConnection_connect(int id) {
    DatabaseConnection* db = DatabaseConnection_getInstance();
    if (db->count < MAX_CONNECTIONS) {
        db->connections[db->count++] = id;
        printf("Connection %d established\n", id);
    } else {
        printf("No more connections available\n");
    }
}

void DatabaseConnection_disconnect(int id) {
    DatabaseConnection* db = DatabaseConnection_getInstance();
    for (int i = 0; i < db->count; i++) {
        if (db->connections[i] == id) {
            for (int j = i; j < db->count - 1; j++) {
                db->connections[j] = db->connections[j + 1];
            }
            db->count--;
            printf("Connection %d closed\n", id);
            return;
        }
    }
    printf("Connection %d not found\n", id);
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        DatabaseConnection_connect(rand() % 100);
        usleep(rand() % 100000);
        DatabaseConnection_disconnect(rand() % 100);
    }
    return 0;
}