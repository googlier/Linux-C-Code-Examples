#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    int id;
    static struct Database* instance;
    Database(int _id) : id(_id) {}
    static struct Database* getInstance(int _id) {
        if (instance == NULL) {
            instance = new Database(_id);
        }
        return instance;
    }
};

struct Database* Database::instance = NULL;

int main() {
    srand(time(0));
    int dbId = rand() % 100;

    struct Database* db = Database::getInstance(dbId);
    printf("Database ID: %d\n", db->id);

    return 0;
}