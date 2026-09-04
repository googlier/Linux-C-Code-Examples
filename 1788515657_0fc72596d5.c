#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

void* factory(const char* type) {
    if (strcmp(type, "Integer") == 0) {
        int* num = (int*)malloc(sizeof(int));
        *num = rand() % 1000;
        return num;
    } else if (strcmp(type, "String") == 0) {
        char* str = (char*)malloc(20 * sizeof(char));
        snprintf(str, 20, "%s", "RandomString");
        return str;
    } else {
        return NULL;
    }
}

void* observer(const void* obj, const char* type) {
    if (strcmp(type, "Integer") == 0) {
        int* num = (int*)obj;
        printf("Observed Integer: %d\n", *num);
    } else if (strcmp(type, "String") == 0) {
        char* str = (char*)obj;
        printf("Observed String: %s\n", str);
    }
}

int main() {
    srand(time(NULL));

    char* types[] = {"Integer", "String"};
    int num_types = sizeof(types) / sizeof(types[0]);

    for (int i = 0; i < MAX_SIZE; i++) {
        int type_index = rand() % num_types;
        const char* type = types[type_index];
        void* obj = factory(type);
        observer(obj, type);
        free(obj);
    }

    return 0;
}