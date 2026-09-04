#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    static struct Database* instance;
    int data;
    Database() { data = rand() % 100; }
    static struct Database* getInstance() {
        if (instance == NULL) {
            instance = new Database();
        }
        return instance;
    }
};
struct Database* Database::instance = NULL;

void queryDatabase() {
    struct Database* db = Database::getInstance();
    printf("Database data: %d\n", db->data);
}

int main() {
    srand(time(0));
    for (int i = 0; i < 5; i++) {
        queryDatabase();
    }
    return 0;
}