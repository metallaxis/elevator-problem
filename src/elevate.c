#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "elevate.h"

// Comparison function for qsort
int compare(const void *a, const void *b) {
    return (*(int64_t *)a - *(int64_t *)b);
}

/*
    Main function to read input and execute the selected mode
    @param argc: argument count
    @param argv: argument vector
    @return returns: 0 on success, 1 on failure
*/
int main(int argc, char **argv) {
    FILE *input;
    Data *data = malloc(sizeof(Data));
    Solution *solution = malloc(sizeof(Solution));

    if (!data || !solution) {
        fprintf(stderr, "Failed memory allocation.\n");
        return 1;
    }

    if (argc > 2) {
        if (!(input = fopen(argv[1], "r"))) {
            fprintf(stderr, "Error reading from file.\n");
            return 1;
        }
        if (fscanf(input, "%li %li", &(data->numPeople), &(data->numStops)) != 2) {
            fprintf(stderr, "Unable to read the full information from the file.\n");
            return 1;
        }

        data->dests = malloc(data->numPeople * sizeof(int64_t));
		for (int64_t i = 0; i < data->numPeople; ++i) {
            if (fscanf(input, "%li", &(data->dests[i])) != 1) {
                fprintf(stderr, "Unable to read the full information from the file.\n");
                return 1;
            }
        }
        fclose(input);

		// Sort and read number of floors
        qsort(data->dests, data->numPeople, sizeof(int64_t), compare);

        // Check which mode to execute
        if (strcmp(argv[2], "--mode=recurse") == 0) {
            if (elevate_recurse(data, solution, 1) == 1) {
                fprintf(stderr, "Something went wrong.\n");
                return 1;
            }
        } else if (strcmp(argv[2], "--mode=brute") == 0) {
            solution->stops.list = malloc(data->numStops * sizeof(int64_t));
            if (elevate_brute(data, solution, 1) == 1) {
                fprintf(stderr, "Something went wrong.\n");
                return 1;
            }
        } else if (strcmp(argv[2], "--mode=memoize") == 0) {
            if (elevate_memoize(data, solution, 1) == 1) {
                fprintf(stderr, "Something went wrong.\n");
                return 1;
            }
        } else if (strcmp(argv[2], "--mode=dp") == 0) {
            solution->stops.list = malloc(data->numStops * sizeof(int64_t));
            char debug = argc > 3 && strcmp(argv[3], "--debug") == 0 ? 1 : 0;
            if (elevate_dp(data, solution, 1, debug) == 1) {
                fprintf(stderr, "Something went wrong.\n");
                return 1;
            }
        } else {
            solution->stops.list = malloc(data->numStops * sizeof(int64_t));
            char debug = argc > 3 && strcmp(argv[3], "--debug") == 0 ? 1 : 0;
            if (elevate_dp(data, solution, 1, debug) == 1) {
                fprintf(stderr, "Something went wrong.\n");
                return 1;
            }
        }
    } else {
        if (argc > 1) fprintf(stderr, "Usage: %s %s --mode=<recurse, brute, memoize, dp>\n", argv[0], argv[1]);
        else fprintf(stderr, "Usage: %s <input file> --mode=<recurse, brute, memoize, dp>\n", argv[0]);
    }

    // Free allocated memory
    if (data) {
        if (argc > 2) free(data->dests);
        free(data);
    }
    if (solution) {
        if (argc > 2 && (strcmp(argv[2], "--mode=brute") == 0 || strcmp(argv[2], "--mode=dp") == 0))
            free(solution->stops.list);
        free(solution);
    }

    return 0;
}
