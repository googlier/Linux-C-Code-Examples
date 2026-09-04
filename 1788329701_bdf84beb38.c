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

void* createDatabase() {
    printf("Creating Database\n");
    return malloc(sizeof(int));
}

int main() {
    srand(time(0));
    int choice = rand() % 2;

    void* db = Singleton(createDatabase);
    if (db != NULL) {
        printf("Database created or retrieved\n");
    }

    db = Singleton(createDatabase);
    if (db != NULL) {
        printf("Database already exists\n");
    }

    free(db);
    return 0;
}