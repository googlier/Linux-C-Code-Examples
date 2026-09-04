#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STR_LEN 100

typedef struct {
    char *data;
} StringHolder;

StringHolder* create_string_holder(const char *initial_data) {
    StringHolder *holder = (StringHolder*)malloc(sizeof(StringHolder));
    holder->data = strdup(initial_data);
    return holder;
}

void free_string_holder(StringHolder *holder) {
    free(holder->data);
    free(holder);
}

void append_string(StringHolder *holder, const char *to_append) {
    char *new_data = realloc(holder->data, strlen(holder->data) + strlen(to_append) + 1);
    if (new_data) {
        strcpy(new_data + strlen(holder->data), to_append);
        holder->data = new_data;
    }
}

void prepend_string(StringHolder *holder, const char *to_prepend) {
    char *new_data = malloc(strlen(holder->data) + strlen(to_prepend) + 1);
    if (new_data) {
        strcpy(new_data, to_prepend);
        strcat(new_data, holder->data);
        free(holder->data);
        holder->data = new_data;
    }
}

int main() {
    srand(time(NULL));
    StringHolder *strHolder = create_string_holder("Hello");
    append_string(strHolder, " World");
    prepend_string(strHolder, "Greetings from ");
    printf("%s\n", strHolder->data);
    free_string_holder(strHolder);
    return 0;
}