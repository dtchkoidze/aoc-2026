#include <fcntl.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <inttypes.h>

#define INPUT "input.txt"

typedef struct node node;
typedef struct node {
    uint64_t val;
    size_t* neighbors;
    size_t nc;
    size_t nn;
} node;

typedef struct graph {
    node* nodes;
    size_t n;
    size_t c;
} graph;


static uint64_t inline g_n_of_3(graph* g) {
    uint64_t c = 0;
    for (size_t i = 0; i < g->n; i++) {
        const node *current = &g->nodes[i];
        if (current->nn == 3) {
            c++;
        }
    }
    return c;
}

static uint64_t next_boundary_neighbor(const graph *g, uint64_t x, uint64_t prev, size_t degree)
{
    for (size_t i = 0; i < g->n; i++) {
        const node *current = &g->nodes[i];
        if (current->val != x) {
            continue;
        }

        for (size_t j = 0; j < current->nn; j++) {
            const node *neighbor = &g->nodes[current->neighbors[j]];
            if (neighbor->val != prev && neighbor->nn == degree) {
                return neighbor->val;
            }
        }

        break;
    }

    return 0;
}

static uint64_t common_neighbor_except(const graph *g, uint64_t a, uint64_t b, uint64_t skip) {
    const node *above = NULL;
    const node *left = NULL;

    for (size_t i = 0; i < g->n; i++) {
        if (g->nodes[i].val == a) {
            above = &g->nodes[i];
        }
        if (g->nodes[i].val == b) {
            left = &g->nodes[i];
        }
    }

    if (above == NULL || left == NULL) {
        return 0;
    }

    for (size_t i = 0; i < above->nn; i++) {
        size_t index = above->neighbors[i];
        uint64_t value = g->nodes[index].val;
        if (value == skip) {
            continue;
        }

        for (size_t j = 0; j < left->nn; j++) {
            if (left->neighbors[j] == index) {
                return value;
            }
        }
    }

    return 0;
}

void draw_graph(graph* g) {
    // ok i need to collect corners first
    uint64_t corners[4] = {0};
    size_t cc = 0;
    for (size_t i = 0; i < g->n; i++) {
        const node *current = &g->nodes[i];
        if (current->nn == 2) {
            corners[cc++] = current->val;
        }
    }

    for (size_t i = 0; i < 4; i++) {
        printf("corner %lu=%lu\n", i, corners[i]);
    }

    // assuming grid is square sidelen:
    // 3 count / 4 + 2 should be len of side no?
    uint64_t side_len = (g_n_of_3(g) / 4) + 2;
    size_t last = side_len - 1;
    printf("side len=%" PRIu64 "\n", side_len);

    uint64_t grid[side_len][side_len];
    memset(&grid, 0, sizeof(grid));
    grid[0][0] = corners[0];
    // grid[0][side_len-1] = corners[1];
    // grid[side_len-1][0] = corners[2];
    // grid[side_len-1][side_len-1] = corners[3];
    printf("grid\n");
    for (size_t i = 0; i < side_len; i++) {
        for (size_t j = 0; j < side_len; j++) {
            printf("%4" PRIu64, grid[i][j]);
        }
        printf("\n\n");
    }

    uint64_t prev = 0;
    for (size_t col = 1; col <= last; col++) {
        uint64_t current = grid[0][col - 1];
        size_t degree = col == last ? 2 : 3;
        uint64_t next = next_boundary_neighbor(g, current, prev, degree);

        if (next == 0) {
            goto invalid_grid;
        }

        grid[0][col] = next;
        prev = current;
    }

    printf("grid\n");
    for (size_t i = 0; i < side_len; i++) {
        for (size_t j = 0; j < side_len; j++) {
            printf("%4" PRIu64, grid[i][j]);
        }
        printf("\n\n");
    }

    prev = grid[0][1];
    for (size_t row = 1; row <= last; row++) {
        uint64_t current = grid[row - 1][0];
        size_t degree = row == last ? 2 : 3;
        uint64_t next = next_boundary_neighbor(g, current, prev, degree);

        if (next == 0) {
            goto invalid_grid;
        }

        grid[row][0] = next;
        prev = current;
    }

    printf("grid\n");
    for (size_t i = 0; i < side_len; i++) {
        for (size_t j = 0; j < side_len; j++) {
            printf("%4" PRIu64, grid[i][j]);
        }
        printf("\n\n");
    }

    prev = grid[last - 1][0];
    for (size_t col = 1; col <= last; col++) {
        uint64_t current = grid[last][col - 1];
        size_t degree = col == last ? 2 : 3;
        uint64_t next = next_boundary_neighbor(g, current, prev, degree);

        if (next == 0) {
            goto invalid_grid;
        }

        grid[last][col] = next;
        prev = current;
    }

    printf("grid\n");
    for (size_t i = 0; i < side_len; i++) {
        for (size_t j = 0; j < side_len; j++) {
            printf("%4" PRIu64, grid[i][j]);
        }
        printf("\n\n");
    }
    prev = grid[0][last - 1];
    for (size_t row = 1; row < last; row++) {
        uint64_t current = grid[row - 1][last];
        uint64_t next = next_boundary_neighbor(g, current, prev, 3);

        if (next == 0) {
            goto invalid_grid;
        }

        grid[row][last] = next;
        prev = current;
    }

    printf("grid\n");
    for (size_t i = 0; i < side_len; i++) {
        for (size_t j = 0; j < side_len; j++) {
            printf("%4" PRIu64, grid[i][j]);
        }
        printf("\n\n");
    }

    for (size_t row = 1; row < last; row++) {
        for (size_t col = 1; col < last; col++) {
            uint64_t value = common_neighbor_except(g,
                grid[row - 1][col],
                grid[row][col - 1],
                grid[row - 1][col - 1]);

            if (value == 0) {
                goto invalid_grid;
            }

            grid[row][col] = value;
        }
    }

    printf("grid\n");
    for (size_t i = 0; i < side_len; i++) {
        for (size_t j = 0; j < side_len; j++) {
            printf("%4" PRIu64, grid[i][j]);
        }
        printf("\n\n");
    }


    uint64_t oldx = 0;
    uint64_t oldy = 0;
    uint64_t xsum = 0;
    uint64_t ysum = 0;

    uint64_t newx = 0;
    uint64_t newy = 0;

    for (size_t i = 0; i < side_len; i++) {
        for (size_t j = 0; j < side_len; j++) {
            uint64_t ptval = grid[i][j];
            if (ptval == 2026) {
                oldx = i;
                oldy = j;
            }

            if (ptval == 3) {
                printf("%" PRIu64 "=at{%lu,%lu}\n", grid[i][j], i,j);
                printf("should be at={56,35}\n");
                xsum = i + 56;
                ysum = j + 35;
            }
        }
    }


    newx = xsum - oldx;
    newy = ysum - oldy;

    printf("new coordinates for=2026={%lu,%lu}\n", newx, newy);


    printf("grid[side_len/2][side_len/2]=%" PRIu64 "\n", grid[side_len/2][side_len/2]);
    return;

    invalid_grid:
        fprintf(stderr, "Could not reconstruct the square grid\n");
}

static void inline gprint(graph* g) {
    printf("graph node count=%lu, capacity=%lu\n", g->n, g->c);
    for (size_t i = 0; i < g->n; i++) {
        const node *current = &g->nodes[i];
        printf("node val=%lu\tnode neighs=", g->nodes[i].val);
        for (size_t j = 0; j < g->nodes[i].nn; j++) {
            size_t index = current->neighbors[j];
            printf("%lu", g->nodes[index].val);
            if (j+1 != g->nodes[i].nn) {
                printf(",");
            }
        }
        printf("\n");
    }
}

uint64_t g4neighnodes_count(graph* g) {
    uint64_t count = 0;
    for (size_t i = 0; i < g->n; i++) {
        const node *current = &g->nodes[i];
        if (current->nn == 4) {
            count++;
        }
    }
    return count;
}

bool gadd(graph* g, node n) {
    if (g->c == g->n) {
        size_t new_cap = g->c == 0 ? 4 : g->c * 2;
        node* tmp = (node*)realloc(g->nodes, new_cap*sizeof(*g->nodes));
        if (tmp == NULL) {
            printf("realloc failed\n");
            return false;
        }
        g->nodes = tmp;
        g->c = new_cap;
    }

    g->nodes[g->n++] = n;
    return true;
}

bool gadd_edge(graph *g, size_t from, size_t to)
{
    if (from >= g->n || to >= g->n) {
        return false;
    }

    node *src = &g->nodes[from];

    if (src->nn == src->nc) {
        size_t new_cap = src->nc == 0 ? 4 : src->nc * 2;
        size_t *tmp = realloc(src->neighbors, new_cap * sizeof *tmp);
        if (tmp == NULL) {
            return false;
        }

        src->neighbors = tmp;
        src->nc = new_cap;
    }

    src->neighbors[src->nn++] = to;
    return true;
}

static size_t get_or_add_node(graph *g, uint64_t id)
{
    for (size_t i = 0; i < g->n; i++) {
        if (g->nodes[i].val == id) {
            return i;
        }
    }

    size_t index = g->n;
    if (!gadd(g, (node){ .val = id })) {
        return SIZE_MAX;
    }

    return index;
}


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

size_t extract_node_and_neighbors(char* line, size_t out[10]) {//neigh count
    size_t count = 0;
    char *pos = NULL;

    for (char *item = strtok_r(line, "-,", &pos);
        item != NULL;
        item = strtok_r(NULL, "-,\r\n", &pos)) {
        if (count == 10) {
            return -1;
        }

        out[count++] = (size_t)atoi(item);
    }

    return count-1;
}

size_t middle_node_val() {
    char* buf = malloc(0);
    if (!read_input_in_buf(buf)) {
        return -1;
    }
    char* delims = "\n";
    graph g = {0};
    graph* gptr = &g;
    gprint(gptr);
    char* line_pos = NULL;
    for (char* item = strtok_r(buf, delims, &line_pos); item != NULL; item = strtok_r(NULL, delims, &line_pos)) {
        printf("%s\n", item);
        size_t ids[10];
        size_t neighbor_count = extract_node_and_neighbors(item, ids);
        if (neighbor_count == SIZE_MAX) {
            return -1;
        }

        size_t from = get_or_add_node(&g, ids[0]);
        if (from == SIZE_MAX) {
            return -1;
        }

        for (size_t i = 0; i < neighbor_count; i++) {
            size_t to = get_or_add_node(&g, ids[i + 1]);
            if (to == SIZE_MAX || !gadd_edge(&g, from, to)) {
                return SIZE_MAX;
            }

            if (from != to && !gadd_edge(&g, to, from)) {
                return SIZE_MAX;
            }
        }
    }

    gprint(gptr);
    printf("count of nodes with 4 neighbours=%" PRIu64 "\n", g4neighnodes_count(gptr));
    draw_graph(gptr);
    return 0;
}



int main(void) {
    middle_node_val();

    return 0;
}
