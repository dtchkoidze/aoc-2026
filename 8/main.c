#include "sds.h"
#include <assert.h>
#include <fcntl.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <inttypes.h>



static bool inline read_input_in_buf(char* out, char* input) {
    int fd;
    off_t size;
    int bytes_read;
    if ((fd = open(input, O_RDONLY)) && fd == -1) {
        perror("open");
        return false;
    }

    size = lseek(fd, 0, SEEK_END);
    if (size == -1) {
        perror("lseek");
        return false;
    }


    if (lseek(fd, 0, SEEK_SET) == -1) {
        perror("set back fda");
        return false;
    }

    char* tmp = (char*) realloc(out, size);
    if (tmp == NULL) {
        perror("realloc");
        return false;
    }

    out = tmp;
    bytes_read = read(fd, out, size);
    if (bytes_read == -1) {
        perror("read");
        return false;
    }

    return true;
}


sds process_seed(sds input, int n, const size_t password_start, const size_t password_len) {
    size_t slen = sdslen(input);
    if (slen > password_start+password_len) {
        printf("sufficient size\n");
        return input;
    }
    size_t start = n-1, take = n;
    sds substr_to_append = sdsnewlen(input+start, take);
    sds newinput = sdsnew(input);
    // sdsfree(input);
    // printf("gen=%d seed=%s\n", n, newinput);

    for (size_t i = sdslen(substr_to_append); i > 0; --i) {
        newinput = sdscatlen(newinput, &substr_to_append[i - 1], 1);
    }

    sdsfree(substr_to_append);
    sdsfree(input);
    return process_seed(newinput, ++n, password_start, password_len);
}

#include <stdint.h>
#include <stdio.h>

static char seed_char_at(const char *seed, uint64_t seed_len, uint64_t index)
{
    while (index >= seed_len) {
        uint64_t pos = index - seed_len;
        uint64_t lo = 1;
        uint64_t hi = pos + 1;
        // printf("pos=%" PRIu64 " lo=1 hi=%" PRIu64 "\n", pos, hi);

        while (lo < hi) {
            uint64_t mid = lo + (hi - lo) / 2;
            unsigned __int128 end = (unsigned __int128)mid * ((unsigned __int128)mid + 1) / 2;

            if (pos < end)
                hi = mid;
            else
                lo = mid + 1;
        }

        uint64_t n = lo;
        uint64_t block_start = (uint64_t)((unsigned __int128)n * (n - 1) / 2);
        uint64_t offset = pos - block_start;
        index = 2 * (n - 1) - offset;
    }

    return seed[index];
}


void password(char* input_fname) {
    char* buf = malloc(0);
    assert(read_input_in_buf(buf, input_fname) == true);
    sds bufstr = sdsnew(buf);
    size_t len = strlen(bufstr);
    if (len > 0 && bufstr[len - 1] == '\n')
        --len;

    int count = 0;
    sds *lines = sdssplitlen(bufstr, len, "\n", 1, &count);
    char* seed = NULL;
    char *start_text = NULL;
    char *length_text = NULL;

    if (lines && count == 3 &&
        strncmp(lines[0], "Seed: ", 6) == 0 &&
        strncmp(lines[1], "Password start: ", 16) == 0 &&
        strncmp(lines[2], "Password length: ", 17) == 0) {
        seed = lines[0] + 6;
        start_text = lines[1] + 16;
        length_text = lines[2] + 17;
    }


    size_t start = atoi(start_text) + 100000000000000;
    size_t plen = atoi(length_text);

    printf("seed=%s\n", seed);
    printf("starts at=%lu\n", start);
    printf("len of=%lu\n", plen);
    printf("initial seed len=%lu\n", strlen(seed));

    // sds processed = process_seed(sdsnew(seed), 1, start, plen);
    // sds processed = process_seed_bigstart(sdsnew(seed), 1, start, plen);
    // sdsrange(processed, start - 1, start + plen - 2);
    // printf("password=%s\n", processed);

    // sdsfree(processed);
    size_t seed_len = strlen(seed);

    printf("password=");
    for (size_t i = 0; i < plen; ++i)
        putchar(seed_char_at(seed, seed_len, start - 1 + i));
    putchar('\n');



    sdsfreesplitres(lines, count);
    return;
}






int main(void) {
    // password("input1");
    password("input2");

    return 0;
}
