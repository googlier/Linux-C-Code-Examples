```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

struct Database {
    int connection_count;
    struct Database* instance;
};

struct Database* get_database_instance() {
    static struct Database db_instance = {0, NULL};
    if (db_instance.instance == NULL) {
        db_instance.instance = &db_instance;
    }
    db_instance.connection_count++;
    return db_instance.instance;
}

void close_database_connection(struct Database* db) {
    if (db != NULL) {
        db->connection_count--;
        if (db->connection_count == 0) {
            // Simulate closing the connection
            printf("Database connection closed\n");
        }
    }
}

int main() {
    srand(time(NULL));
    int num_connections = rand() % 10 + 1;
    struct Database* db = get_database_instance();
    printf("Number of connections: %d\n", num_connections);

    // Simulate closing connections
    for (int i = 0; i < num_connections; i++) {
        close_database_connection(db);
    }

    return 0;
}
```