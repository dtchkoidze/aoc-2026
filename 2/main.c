#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <inttypes.h>
const char waypoint[] = "roygbv";

void rearrange_for_best(char program[], size_t len) {
    size_t counts[UCHAR_MAX + 1] = {0};

    for (size_t i = 0; i < len; i++) {
        counts[(unsigned char)program[i]]++;
    }

    const size_t num_colors = sizeof(waypoint) - 1;
    size_t out = 0;

    for (size_t offset = 0; offset < num_colors; offset++) {
        size_t idx = (num_colors - offset) % num_colors;
        unsigned char color = (unsigned char)waypoint[idx];

        for (size_t copies = counts[color]; copies > 0; copies--) {
            program[out++] = (char)color;
        }
    }
}

uint64_t distance(char program[], size_t len) {
    rearrange_for_best(program, len);
    uint64_t distance = 0;
    size_t next_dest_idx = 0;
    size_t program_max = len  / sizeof(program[0]) - 1;
    printf("max program idx: %lu\n", program_max);
    size_t current_pos = 0;
    char prev_char = 'r';

    while (next_dest_idx <= program_max) {
        uint64_t distance_to_dest = 0;
        char next_dest = program[next_dest_idx];
        for (size_t i = current_pos; ; i++) {
            // printf("i = %lu\n", i);
            // printf("searchin for %c\n", next_dest);
            size_t idx = i % (sizeof(waypoint) / sizeof(waypoint[0])-1);
            char pt = waypoint[idx];
            // printf("in waypoint %lu:%c\n", idx, pt);
            if (pt == next_dest) {
                // printf("came to dest\n");
                // printf("previous one was: %c\n", prev_char);
                if (pt == prev_char) {
                    distance_to_dest += 6;
                }
                current_pos = i;
                prev_char = pt;
                break;
            }
            distance_to_dest += 1;
        }
        // printf("distance to dest was: %lu\n", distance_to_dest);
        distance += distance_to_dest;
        next_dest_idx++;
    }

    return distance;
}

int main(void) {
    char input_program[] = "bbgorbobbobvbbrgrvrroovoovvgggooovbogboobvoogroorrvbgborgrorroogboobvoboroovrobbovgbovrborooroboorobgoorrbbvoobboogrrvbrgbvoboogbvbvrboroogovrgggrorgbooogboogrrovooovbbogvorbgobgrvggbogbvorvvgbbboborbbgovroogoogoorgoovgbgbvrorrorbovrogrgvrrooogoooggvoovovborgogroboorbbgggrooroorrorbgobrbrgbbogbrbogrrorgrvrroovvbbobgbogoorggborooooogbgvrbobbooovrgrbvrorgovbovbgbvggrogrrbgovvrgbovorvgbgovoooogrobggbrvgrrgrobgorbrvoogrogooboobrrgobbrbgoorvbrogvbgrbbbbgbobgbbgovbvogorbbboobvvvooobrogvgovvboggrrvborobrbrgrrrrgrrggobgbobbggroorogoobrbbrbobbbbggrgorooggrgroorobbrgvrorbbbbovbrgrbroogoobobbboggvobrrobrovgvrbvgroorgbgogovrorbvvbobbbobvggrrborgbrvovvvgvorbobgboobbbbgoorboggrobrbrggvgrbvbgbvvrggobvoororobgbvrgbgbbooooobbooborrogggorovgbbobgbbvrggovogobboobgrrrbbgborbbrvgrbbvvvbgbrvooooororobobvgrovogvrvogoogbvoobrgrovboobrbgovboboboobgbvvoorbogbggbbvrovrgggovrbovogggovbggboobbbgggrobobgobbvoorborbooogvbvvgbgrogrrrbobggvvgoorrvrooobroboroorobgbogrgorbgvbgogogvboooobrrrrogrggrvrbovobogbvoboogovbbrobobbggv";
    char pone[] = "obbvb";
    char ptwo[] = "vbgyor";
    char pthree[] = "vvvvvv";
    printf("distance obbvb: %" PRIu64 "\n", distance(pone, 5));
    printf("distance vbgyor: %" PRIu64 "\n", distance(ptwo, 6));
    printf("distance vvvvvv: %" PRIu64 "\n", distance(pthree, 6));
    printf("distance input: %" PRIu64 "\n", distance(input_program, (sizeof(input_program)/sizeof(input_program[0])) - 1));

    return 0;
}
