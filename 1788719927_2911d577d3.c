#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

struct Database {
    char *data;
    struct Database *instance;
};

struct Database* getInstance() {
    static struct Database *instance = NULL;
    if(instance == NULL) {
        instance = (struct Database*)malloc(sizeof(struct Database));
        instance->data = (char*)malloc(100 * sizeof(char));
        snprintf(instance->data, 100, "Data Initialized");
    }
    return instance;
}

void displayData() {
    struct Database *db = getInstance();
    printf("%s\n", db->data);
}

int main() {
    srand(time(0));
    int choice = rand() % 3 + 1;

    if(choice == 1) {
        displayData();
    } else if(choice == 2) {
        printf("Data not displayed\n");
    } else {
        printf("Unknown choice\n");
    }

    return 0;
}