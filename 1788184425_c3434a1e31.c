#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    static struct Database* instance;
    int data;
    struct Database() {
        srand(time(NULL));
        data = rand() % 100;
    }
    static struct Database* getInstance() {
        if (instance == NULL) {
            instance = new Database();
        }
        return instance;
    }
};

struct Database* Database::instance = NULL;

int main() {
    struct Database* db = Database::getInstance();
    printf("Database Data: %d\n", db->data);
    return 0;
}