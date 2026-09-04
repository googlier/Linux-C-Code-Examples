#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct Database {
    int connections[MAX_CONNECTIONS];
    int count;
    struct Database* instance;
} Database;

Database* getDatabase() {
    static Database* instance = NULL;
    if (instance == NULL) {
        instance = (Database*)malloc(sizeof(Database));
        instance->count = 0;
    }
    return instance;
}

void connectDatabase(int id) {
    Database* db = getDatabase();
    if (db->count < MAX_CONNECTIONS) {
        db->connections[db->count++] = id;
        printf("Connection %d established\n", id);
    } else {
        printf("Max connections reached\n");
    }
}

void disconnectDatabase(int id) {
    Database* db = getDatabase();
    for (int i = 0; i < db->count; i++) {
        if (db->connections[i] == id) {
            for (int j = i; j < db->count - 1; j++) {
                db->connections[j] = db->connections[j + 1];
            }
            db->count--;
            printf("Connection %d disconnected\n", id);
            return;
        }
    }
    printf("Connection %d not found\n", id);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        connectDatabase(rand() % 100);
    }

    for (int i = 0; i < 5; i++) {
        disconnectDatabase(rand() % 100);
    }

    return 0;
}