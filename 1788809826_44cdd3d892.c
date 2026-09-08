#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* Singleton(void* (*creator)()) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = creator();
    }
    return instance;
}

void* CreateDatabaseConnection() {
    printf("Creating database connection...\n");
    return (void*)malloc(sizeof(void*));
}

void CloseDatabaseConnection(void* connection) {
    printf("Closing database connection...\n");
    free(connection);
}

int main() {
    srand(time(NULL));

    void* connection = Singleton(CreateDatabaseConnection);

    printf("Using database connection...\n");

    CloseDatabaseConnection(connection);

    return 0;
}