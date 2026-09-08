#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_CONNECTIONS 10
typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
    int (*connect)(int);
} Database;

Database* getDatabaseInstance() {
    static Database db;
    if (db.count == 0) {
        db.count = 0;
        db.connect = NULL;
    }
    return &db;
}

int connectToDatabase(int id) {
    Database* db = getDatabaseInstance();
    if (db->count < MAX_CONNECTIONS) {
        db->connections[db->count++] = id;
        printf("Connected to database with ID: %d\n", id);
        return 0;
    } else {
        printf("Database connection limit reached\n");
        return -1;
    }
}

int main() {
    srand(time(NULL));

    Database* db = getDatabaseInstance();
    db->connect = connectToDatabase;

    int ids[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
    for (int i = 0; i < 11; i++) {
        int id = ids[i];
        int result = db->connect(id);
        if (result != 0) {
            break;
        }
    }

    return 0;
}