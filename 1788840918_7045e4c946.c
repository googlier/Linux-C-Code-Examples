#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Database {
    int id;
    struct Database* instance;
};

struct Database* get_database_instance() {
    static struct Database* instance = NULL;
    if (instance == NULL) {
        instance = (struct Database*)malloc(sizeof(struct Database));
        instance->id = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef void (*DatabaseOperation)(int);

void insert_data(int id) {
    printf("Inserting data with id: %d\n", id);
}

void update_data(int id) {
    printf("Updating data with id: %d\n", id);
}

void delete_data(int id) {
    printf("Deleting data with id: %d\n", id);
}

int main() {
    srand(time(0));
    struct Database* db = get_database_instance();
    printf("Database ID: %d\n", db->id);

    DatabaseOperation operations[] = {insert_data, update_data, delete_data};
    int num_operations = sizeof(operations) / sizeof(operations[0]);

    for (int i = 0; i < 5; i++) {
        int operation_index = rand() % num_operations;
        operations[operation_index](db->id);
    }

    return 0;
}