#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} Database;

Database* getDatabase() {
    static Database instance;
    if (instance.count == 0) {
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            instance.connections[i] = i;
        }
        instance.count = MAX_CONNECTIONS;
    }
    return &instance;
}

int connectToDatabase(int id) {
    Database* db = getDatabase();
    if (id >= 0 && id < db->count) {
        return db->connections[id];
    }
    return -1;
}

int main() {
    srand(time(NULL));
    int id = rand() % MAX_CONNECTIONS;
    int result = connectToDatabase(id);
    if (result != -1) {
        printf("Connected to database with id: %d\n", result);
    } else {
        printf("Failed to connect to database\n");
    }
    return 0;
}