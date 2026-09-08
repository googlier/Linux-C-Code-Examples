#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Database {
    char data[100];
    struct Database* instance;
};

struct Database* getInstance() {
    static struct Database instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
    }
    return instance.instance;
}

void setData(struct Database* db, char* data) {
    strcpy(db->data, data);
}

void getData(struct Database* db) {
    printf("Data: %s\n", db->data);
}

int main() {
    srand(time(NULL));

    struct Database* db = getInstance();
    int randomNumber = rand() % 100;
    char buffer[20];
    sprintf(buffer, "Random Number: %d", randomNumber);
    setData(db, buffer);

    getData(db);

    return 0;
}