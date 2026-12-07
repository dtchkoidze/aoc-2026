#include <fcntl.h>
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <inttypes.h>


#define INPUT "input2"
#define OBJ_NAMES_MAX 1000

static bool inline read_input_in_buf(char* out) {
    int fd;
    off_t size;
    int bytes_read;
    if ((fd = open(INPUT, O_RDONLY)) && fd == -1) {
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


typedef struct point {
    uint64_t x;
    uint64_t y;
} point;

void print_point(point p) {
    printf("point: {%" PRIu64 ",%" PRIu64 "}\n", p.x, p.y);
}

typedef struct instr {
    char* full_instr;
} instr;

static size_t get_or_add_name(char names[][11], size_t* count,
    size_t capacity, const char* name) {
    if (name == NULL || strlen(name) > 10) {
        return SIZE_MAX;
    }

    for (size_t i = 0; i < *count; i++) {
        if (strcmp(names[i], name) == 0) {
            return i;
        }
    }

    if (*count == capacity) {
        return SIZE_MAX;
    }

    size_t index = *count;
    strcpy(names[index], name);
    (*count)++;
    return index;
}

static inline bool is_between(const char* instr) {
    char word[9];

    if (sscanf(instr, "%*s %*s %8s", word) != 1) {
        return false;
    }

    return strcmp(word, "between") == 0;
}

static inline bool is_literal(const char* instr) {
    char word[4];

    if (sscanf(instr, "%*s %*s %3s", word) != 1) {
        return false;
    }

    return strcmp(word, "at") == 0;
}

static bool next_token(const char** pos, const char** token, size_t* len) {
    const char* delim = " \t\r\n";
    const char* start = *pos + strspn(*pos, delim);

    if (*start == '\0') {
        return false;
    }

    *len = strcspn(start, delim);
    *token = start;
    *pos = start + *len;
    return true;
}

instr instrmap[OBJ_NAMES_MAX] = {0};
char names[OBJ_NAMES_MAX][11];

point rec_find(instr* start, size_t* name_count) {
    point p = {0};
    char* instruction = start->full_instr;
    printf("starting instruction=%s\n", instruction);
    if (is_between(instruction)) {
        printf("between instruction\n");
        const char* pos = instruction;
        const char* token;
        size_t len;
        char left[11] = {0};
        char right[11] = {0};
        size_t c = 0;

        while (next_token(&pos, &token, &len)) {
            if (c == 3 || c == 5) {
                if (len >= sizeof(left)) {
                    break;
                }

                char* dest = c == 3 ? left : right;
                memcpy(dest, token, len);
                dest[len] = '\0';

                if (c == 5) {
                    break;
                }
            }

            c++;
        }

        if (left[0] == '\0' || right[0] == '\0') {
            fprintf(stderr, "missing or too-long object name\n");
            return p;
        }

        printf("left=%s, right=%s\n", left, right);
        size_t left_idx = get_or_add_name(names, name_count, OBJ_NAMES_MAX, left);
        size_t right_idx = get_or_add_name(names, name_count, OBJ_NAMES_MAX, right);
        instr leftintr = instrmap[left_idx];
        instr rightinstr = instrmap[right_idx];
        point leftp = rec_find(&leftintr, name_count);
        point rightp = rec_find(&rightinstr, name_count);
        printf("point of=%s\n", left);
        print_point(leftp);
        printf("point of=%s\n", right);
        print_point(rightp);

        p.x = (leftp.x + rightp.x) / 2;
        p.y = (leftp.y + rightp.y) / 2;
        return p;

    } else if (is_literal(instruction)) {
        printf("literal instruction\n");
        if (sscanf(instruction, "%*s is at %" SCNu64 ",%" SCNu64, &p.x, &p.y) != 2) {
            fprintf(stderr, "invalid literal instruction: %s\n", instruction);
            return (point){0};
        }
        return p;

    } else { //relative
        printf("relative instruction\n");
        char from[11] = {0};
        int64_t dx;
        int64_t dy;

        if (sscanf(instruction, "%*s is %" SCNd64 ",%" SCNd64 " from %10s", &dx, &dy, from) != 3) {
            fprintf(stderr, "invalid relative instruction: %s\n", instruction);
            return p;
        }

        if (from[0] == '\0') {
            fprintf(stderr, "missing or too-long source name\n");
            return p;
        }

        printf("from=%s\n", from);
        int from_idx = get_or_add_name(names, name_count, OBJ_NAMES_MAX, from);
        instr frominstr = instrmap[from_idx];
        point fromp = rec_find(&frominstr, name_count);
        printf("point of=%s\n", from);
        print_point(fromp);

        p.x = fromp.x + dx;
        p.y = fromp.y + dy;
        return p;
    }

    return p;
}

typedef struct coords_ret {
    point shovel_point;
    point x_point;
} coords_ret;



// THIS ONE AINT MINE WHAT THE ACTUAL FUCK?
static bool find_x(point* out) {
    enum { LIMIT = OBJ_NAMES_MAX, RHS_X = LIMIT, RHS_Y = LIMIT + 1 };
    double (*rows)[LIMIT + 2] = calloc(LIMIT, sizeof(*rows));
    if (rows == NULL) {
        return false;
    }

    FILE* input = fopen(INPUT, "r");
    if (input == NULL) {
        free(rows);
        return false;
    }

    bool ok = false;
    char names[LIMIT][11] = { "X" };
    size_t name_count = 1;
    size_t n = 0;
    char line[128];

    while (fgets(line, sizeof(line), input) != NULL) {
        char name[11], a[11], b[11];
        int end;

        if (sscanf(line, "%10s%n", name, &end) != 1) {
            continue;
        }

        size_t id = get_or_add_name(names, &name_count, LIMIT, name);
        if (id == SIZE_MAX || n == LIMIT) {
            goto done;
        }

        double* row = rows[n++];
        row[id] = 1;

        if (sscanf(line + end, " is at %lf,%lf",
            &row[RHS_X], &row[RHS_Y]) == 2) {
            continue;
        }

        if (sscanf(line + end, " is between %10s and %10s", a, b) == 2) {
            size_t left = get_or_add_name(names, &name_count, LIMIT, a);
            size_t right = get_or_add_name(names, &name_count, LIMIT, b);
            if (left == SIZE_MAX || right == SIZE_MAX) {
                goto done;
            }

            row[id] = 2;
            row[left] -= 1;
            row[right] -= 1;
        } else if (sscanf(line + end, " is %lf,%lf from %10s",
            &row[RHS_X], &row[RHS_Y], a) == 3) {
            size_t from = get_or_add_name(names, &name_count, LIMIT, a);
            if (from == SIZE_MAX) {
                goto done;
            }

            row[from] -= 1;
        } else {
            goto done;
        }
    }

    if (ferror(input)) {
        goto done;
    }

    size_t x_col = name_count - 1;
    for (size_t i = 0; i < n; i++) {
        double tmp = rows[i][0];
        rows[i][0] = rows[i][x_col];
        rows[i][x_col] = tmp;
    }

    size_t pivot = 0;
    for (size_t col = 0; col < name_count && pivot < n; col++) {
        size_t best = pivot;
        for (size_t i = pivot + 1; i < n; i++) {
            if (fabs(rows[i][col]) > fabs(rows[best][col])) {
                best = i;
            }
        }

        if (fabs(rows[best][col]) < 1e-10) {
            continue;
        }

        for (size_t j = 0; j < LIMIT + 2; j++) {
            double tmp = rows[pivot][j];
            rows[pivot][j] = rows[best][j];
            rows[best][j] = tmp;
        }

        double divisor = rows[pivot][col];
        if (col == x_col) {
            double x = round(rows[pivot][RHS_X] / divisor);
            double y = round(rows[pivot][RHS_Y] / divisor);

            if (x >= 0 && x < 0x1p64 && y >= 0 && y < 0x1p64) {
                *out = (point){ .x = (uint64_t)x, .y = (uint64_t)y };
                ok = true;
            }
            break;
        }

        for (size_t i = pivot + 1; i < n; i++) {
            double factor = rows[i][col] / divisor;
            if (fabs(factor) < 1e-10) {
                continue;
            }

            rows[i][col] = 0;
            for (size_t j = col + 1; j < name_count; j++) {
                rows[i][j] -= factor * rows[pivot][j];
            }

            rows[i][RHS_X] -= factor * rows[pivot][RHS_X];
            rows[i][RHS_Y] -= factor * rows[pivot][RHS_Y];
        }

        pivot++;
    }

done:
    fclose(input);
    free(rows);
    return ok;
}

coords_ret coords() {
    coords_ret ret = {};
    size_t name_count = 0;
    char* buf = malloc(0);
    if (!read_input_in_buf(buf)) {
        printf("failed to read input\n");
        return ret;
    }

    char* line_pos = NULL;
    for (char* instr = strtok_r(buf, "\n", &line_pos); instr != NULL; instr = strtok_r(NULL, "\n", &line_pos)) {
        const char* start = instr + strspn(instr, " \t");
        size_t len = strcspn(start, " \t\r");

        char name[11];
        if (len == 0 || len >= sizeof(name)) {
            fprintf(stderr, "invalid object name\n");
            continue;
        }

        memcpy(name, start, len);
        name[len] = '\0';
        size_t idx = get_or_add_name(names, &name_count, OBJ_NAMES_MAX, name);
        if (idx == SIZE_MAX) {
            fprintf(stderr, "name='%s', name_count=%zu\n", name, name_count);
            break;
        }

        instrmap[idx].full_instr = instr;
    }

    int start_idx_shovel = get_or_add_name(names, &name_count, OBJ_NAMES_MAX, "SHOVEL");
    point shovelp = rec_find(&instrmap[start_idx_shovel], &name_count);

    // int start_idx_x = get_or_add_name(names, &name_count, OBJ_NAMES_MAX, "X");
    // point xp = rec_find(&instrmap[start_idx_x], &name_count);

    ret.shovel_point = shovelp;
    find_x(&ret.x_point);

    return ret;
}


int main(void) {
    coords_ret r = coords();
    printf("shovel coords: {%" PRIu64 ",%" PRIu64 "}\n", r.shovel_point.x, r.shovel_point.y);
    printf("x coords: {%" PRIu64 ",%" PRIu64 "}\n", r.x_point.x, r.x_point.y);

    return 0;
}
