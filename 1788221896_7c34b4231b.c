#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 100

typedef struct {
    char* data;
} StringHolder;

void* create_string_holder(const char* initial_data) {
    StringHolder* holder = (StringHolder*)malloc(sizeof(StringHolder));
    holder->data = strdup(initial_data);
    return holder;
}

void append_to_string_holder(void* holder, const char* to_append) {
    StringHolder* holder_ptr = (StringHolder*)holder;
    int len = strlen(holder_ptr->data);
    holder_ptr->data = realloc(holder_ptr->data, len + strlen(to_append) + 1);
    strcat(holder_ptr->data, to_append);
}

void free_string_holder(void* holder) {
    StringHolder* holder_ptr = (StringHolder*)holder;
    free(holder_ptr->data);
    free(holder_ptr);
}

int main() {
    void* holder = create_string_holder("Hello");
    append_to_string_holder(holder, ", World!");
    printf("%s\n", ((StringHolder*)holder)->data);
    free_string_holder(holder);
    return 0;
}