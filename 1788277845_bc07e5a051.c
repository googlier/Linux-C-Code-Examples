#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int id;
    int connection_count;
    int max_connections;
} Database;

Database* db_instance = NULL;

Database* get_db_instance() {
    if (db_instance == NULL) {
        db_instance = (Database*)malloc(sizeof(Database));
        db_instance->id = 1;
        db_instance->connection_count = 0;
        db_instance->max_connections = MAX_CONNECTIONS;
    }
    return db_instance;
}

int connect_to_db() {
    Database* db = get_db_instance();
    if (db->connection_count >= db->max_connections) {
        return -1;
    }
    db->connection_count++;
    return db->id;
}

void disconnect_from_db(int id) {
    Database* db = get_db_instance();
    if (id == db->id) {
        db->connection_count--;
    }
}

int main() {
    srand(time(0));

    int id = connect_to_db();
    if (id == -1) {
        printf("Max connections reached\n");
    } else {
        printf("Connected to database with id: %d\n", id);
    }

    disconnect_from_db(id);
    printf("Disconnected from database with id: %d\n", id);

    return 0;
}