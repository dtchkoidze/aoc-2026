#include <inttypes.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>

uint64_t general_case(char *str) {
    // printf("string=%s\n", str);
    size_t len = strlen(str);
    // printf("len=%lu\n", len);
    if (len == 0) {
        return 0;
    }

    char map[len];

    for (size_t i = 1; i < len; i++) {
        memset(map, 0, i);
        size_t j;

        for (j = 0; j < len; j++) {
            if (str[j] == '?') {
                continue;
            }

            size_t slot = j % i;
            if (map[slot] != 0 && map[slot] != str[j]) {
                break;
            }

            map[slot] = str[j];
        }

        if (j == len) {
            return i;
        }
    }

    return len;
}



uint64_t instruction_count(char* input[], size_t len) {
    uint64_t total_cost = 0;
    for (size_t i = 0; i < len; i++) {
        char* strline = input[i];
        uint64_t gcase = general_case(strline);
        total_cost += gcase;
    }

    return total_cost;
}



// "?rv",
// "rb?v"
// g??y??

int main(void) {
    int fd = 0;
    int bytes_read = 0;
    off_t size;
    if ((fd = open("input.txt", O_RDONLY)) && fd == -1) {
        perror("open");
        return -1;
    }

    size = lseek(fd, 0, SEEK_END);
    if (size == -1) {
        perror("lseek");
        return -1;
    }


    if (lseek(fd, 0, SEEK_SET) == -1) {
        perror("set back fda");
        return -1;
    }

    char *input = malloc((size_t)size + 1);
    if (input == NULL) {
        perror("malloc");
        return -1;
    }


    bytes_read = read(fd, input, size);
    if (bytes_read == -1) {
        perror("read");
        return -1;
    }

    input[bytes_read] = '\0';
    printf("input=%s\n", input);

    size_t capacity = 1;
    for (ssize_t i = 0; i < bytes_read; i++) {
        if (input[i] == '\n') {
            capacity++;
        }
    }

    char **lines = malloc(capacity * sizeof *lines);
    if (lines == NULL) {
        perror("malloc");
        return 1;
    }

    size_t dst = 0;

    for (size_t src = 0; input[src] != '\0'; src++) {
        if (input[src] != '\n') {
            input[dst++] = input[src];
        }
    }

    input[dst] = '\0';
    // size_t count = 0;
    // for (char *line = strtok(input, "\r\n");
    //      line != NULL;
    //      line = strtok(NULL, "\r\n")) {
    //     lines[count++] = line;
    // }

    // printf("instruction count=%" PRIu64 "\n", instruction_count(lines, count));
    printf("instruction count as whole shit=%" PRIu64 "\n", general_case(input));
    return 0;
}
