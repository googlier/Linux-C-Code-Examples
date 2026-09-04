#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* create_object(char* type);
void destroy_object(void* obj);

int main() {
    srand(time(NULL));
    char* types[] = {"Factory", "Singleton", "Strategy"};
    int type_index = rand() % 3;
    char* type = types[type_index];

    void* obj = create_object(type);

    destroy_object(obj);

    return 0;
}

void* create_object(char* type) {
    if (strcmp(type, "Factory") == 0) {
        return malloc(sizeof(int));
    } else if (strcmp(type, "Singleton") == 0) {
        static void* instance = NULL;
        if (instance == NULL) {
            instance = malloc(sizeof(int));
        }
        return instance;
    } else if (strcmp(type, "Strategy") == 0) {
        int* strategy = malloc(sizeof(int));
        *strategy = rand() % 100;
        return strategy;
    }
    return NULL;
}

void destroy_object(void* obj) {
    free(obj);
}