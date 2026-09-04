#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* create_object(int type);
void delete_object(void* obj);

int main() {
    srand(time(NULL));
    int type = rand() % 2;

    void* obj = create_object(type);

    if (obj != NULL) {
        delete_object(obj);
    }

    return 0;
}

void* create_object(int type) {
    if (type == 0) {
        return malloc(sizeof(int));
    } else {
        return malloc(sizeof(char));
    }
}

void delete_object(void* obj) {
    free(obj);
}