#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "elevate.h"

/*
    Function to compute the cost from 'from' to 'to'
    @param data: pointer to the input data
    @param from: starting floor
    @param to: ending floor
    @return the computed cost as int64_t.
*/
static int64_t fw(Data *data, int64_t from, int64_t to) {
    int64_t cost = 0;
    for (int64_t i = 0; i < data->numPeople; ++i) {
        int64_t di = data->dests[i];
        if (di > from && to == INFINITE) cost+= di - from;
        else if (di > from && di <= to) {
            cost+= di - from < to - di ? di - from : to - di;
        }
    }
	return cost;
}

/*
    Memoization function to compute the minimum cost
    @param data: pointer to the input data
    @param M: memoization table
    @param i: current stop index
    @param j: current floor
    @return the computed minimum cost as int64_t.
*/
int64_t memoize(Data *data, int64_t **M, int64_t i, int64_t j) {
    int64_t bestCost = INFINITE;

    // Check if already computed
    if (M[i][j] != UNCOMPUTED) return M[i][j];

    if (i == 0) {
        int64_t cost = fw(data, 0, INFINITE);
        M[i][j] = cost;
        return cost;
    }

    for (int64_t k = 0; k <= j; ++k) {
        int64_t prevCost = memoize(data, M, i-1, k);

        // If previous cost is infinite, skip
        if (prevCost == INFINITE) continue;

        // Use the given function to compute the cost
        int64_t cost = prevCost
            - fw(data, k, INFINITE)
            + fw(data, k, j)
            + fw(data, j, INFINITE);

        if (cost < bestCost || bestCost == INFINITE) bestCost = cost;
    }
    M[i][j] = bestCost;
    return bestCost;
}

int64_t elevate_memoize(Data *data, Solution *solution, char printCheck) {
    int64_t globalMinCost = INFINITE;
    int64_t last = 0;

    int64_t **M = malloc((data->numStops+1) * sizeof(int64_t*));
    if (!M) {
        fprintf(stderr, "Failed memory allocation.\n");
        return 1;
    }
    for (int64_t j = 0; j <= data->numStops; ++j) {
        M[j] = malloc((data->dests[data->numPeople-1]+1) * sizeof(int64_t));
        if (!M[j]) {
            fprintf(stderr, "Failed memory allocation.\n");
            return 1;
        }
        for (int64_t k = 0; k <= data->dests[data->numPeople-1]; ++k) M[j][k] = UNCOMPUTED;
    }

    for (int64_t j = 0; j < data->numPeople; ++j) {
        int64_t currentCost = memoize(data, M, data->numStops, data->dests[j]);

        if (currentCost < globalMinCost || globalMinCost == INFINITE) {
            globalMinCost = currentCost;
            last = data->dests[j];
        }
    }
    solution->stops.last = last;
    solution->cost = globalMinCost;

    // Free allocated memory
    for (int64_t j = 0; j <= data->numStops; ++j) free(M[j]);
    free(M);

    // Print result if required
    if (printCheck)
        if (print(data, solution, 2) == 0) return 0;
        else return 1;
    else return 0;
}
