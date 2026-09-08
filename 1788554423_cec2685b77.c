#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int id;
    int used;
} Connection;

Connection connections[MAX_CONNECTIONS];

Connection* get_connection() {
    static Connection* instance = NULL;
    if (instance == NULL) {
        srand(time(NULL));
        int id = rand() % MAX_CONNECTIONS;
        instance = &connections[id];
        instance->id = id;
        instance->used = 0;
    }
    return instance;
}

void use_connection() {
    Connection* conn = get_connection();
    if (!conn->used) {
        conn->used = 1;
        printf("Using connection %d\n", conn->id);
    } else {
        printf("Connection %d already in use\n", conn->id);
    }
}

int main() {
    use_connection();
    use_connection();
    use_connection();
    use_connection();
    use_connection();
    return 0;
}