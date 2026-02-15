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

int64_t elevate_dp(Data *data, Solution *solution, char printCheck, char debug) {
    int64_t **M = malloc((data->numStops+1) * sizeof(int64_t*));
    int64_t **P = malloc((data->numStops+1) * sizeof(int64_t*));
    if (!M || !P) {
        fprintf(stderr, "Failed memory allocation.\n");
        return 1;
    }
    for (int64_t j = 0; j <= data->numStops; ++j) {
        M[j] = malloc((data->dests[data->numPeople-1]+1) * sizeof(int64_t));
        P[j] = malloc((data->dests[data->numPeople-1]+1) * sizeof(int64_t));
        if (!M[j] || !P[j]) {
            fprintf(stderr, "Failed memory allocation.\n");
            return 1;
        }
        for (int64_t k = 0; k <= data->dests[data->numPeople-1]; ++k) {
            M[j][k] = UNCOMPUTED;
            P[j][k] = UNCOMPUTED;
        }
    }

    int64_t baseCost = fw(data, 0, INFINITE);
    for (int64_t j = 0; j <= data->dests[data->numPeople-1]; ++j) M[0][j] = baseCost;

    for (int64_t i = 1; i <= data->numStops; ++i) {
        for (int64_t j = 0; j <= data->dests[data->numPeople-1]; ++j) {
            int64_t bestCost = INFINITE;
            int64_t bestK = -1;

            for (int64_t k = 0; k <= j; ++k) {
                int64_t cost = M[i-1][k]
                    - fw(data, k, INFINITE)
                    + fw(data, k, j)
                    + fw(data, j, INFINITE);

                if (cost < bestCost || bestCost == INFINITE) {
                    bestCost = cost;
                    bestK = k;
                }
            }
            M[i][j] = bestCost;
            P[i][j] = bestK; 
        }
    }

    // Default initializations
    int64_t bestLast = 0;
    int64_t bestCost = INFINITE;

    for (int64_t j = 0; j <= data->dests[data->numPeople-1]; ++j) {
        if (M[data->numStops][j] < bestCost || bestCost == INFINITE) {
            bestCost = M[data->numStops][j];
            bestLast = j;
        }
    }

    solution->cost = bestCost;

    int64_t currentFloor = bestLast;
    for (int64_t i = data->numStops; i >= 1; --i) {
        solution->stops.list[i-1] = currentFloor;
        currentFloor = P[i][currentFloor];
    }

    if (debug) {
        for (int64_t j = 0; j <= data->numStops; ++j) {
            for (int64_t k = 0; k <= data->dests[data->numPeople-1]; ++k) {
                printf("%li ", M[j][k]);
            }
            printf("\n");
        }
    }

    // Free allocated memory
    for (int64_t i = 0; i <= data->numStops; ++i) {
        free(M[i]);
        free(P[i]);
    }
    free(M);
    free(P);

    // Print result if required
    if (printCheck)
        if (print(data, solution, 3) == 0) return 0;
        else return 1;
    else return 0;
}
