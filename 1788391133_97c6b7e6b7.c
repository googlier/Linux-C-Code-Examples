#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Database {
    static struct Database* getInstance();
    void query(const char* sql);
    struct Database* instance;
};

struct Database* Database::instance = NULL;

struct Database* Database::getInstance() {
    if (instance == NULL) {
        instance = (struct Database*)malloc(sizeof(struct Database));
        printf("Database instance created\n");
    }
    return instance;
}

void Database::query(const char* sql) {
    printf("Executing query: %s\n", sql);
}

// Factory Method Pattern
typedef struct {
    void (*execute)();
} Command;

void executeQuery(const char* sql) {
    struct Database* db = Database::getInstance();
    db->query(sql);
}

Command* createCommand(const char* sql) {
    Command* command = (Command*)malloc(sizeof(Command));
    command->execute = (void (*)(void))executeQuery;
    command->execute((void*)sql);
    return command;
}

// Usage
int main() {
    srand(time(0));
    int sql_type = rand() % 2;
    const char* sql1 = "SELECT * FROM users";
    const char* sql2 = "UPDATE users SET name = 'John' WHERE id = 1";

    Command* command = createCommand(sql_type ? sql1 : sql2);
    free(command);
    return 0;
}