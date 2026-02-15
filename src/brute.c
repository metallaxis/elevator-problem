#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "elevate.h"

/*
    Function to compute the absolute value of a 64-bit integer
    @param num: the input integer
    @return the absolute value as int64_t.
*/
int64_t abs64(int64_t num) {
    return num > 0 ? num : -num;
}

/*
    Function to calculate the total cost for given stops
    @param data: pointer to the input data
    @param stops: array of stop floors
    @return the total cost as int64_t.
*/
int64_t calculate_full_cost(Data *data, int64_t *stops) {
    int64_t totalCost = 0;

    for (int64_t j = 0; j < data->numPeople; ++j) {
        int64_t dest = data->dests[j];

        int64_t minCost = dest;

        for (int64_t i = 0; i < data->numStops; ++i) {
            int64_t cost = abs64(dest - stops[i]);

            if (cost < minCost) {
                minCost = cost;
            }
        }
        totalCost+= minCost;
    }

    return totalCost;
}

/*
    Recursive helper function for brute force search
    @param data: pointer to the input data
    @param level: current recursion level
    @param start: starting index for stops
    @param currentStops: array of current stops
    @param bestCost: pointer to the best cost found
    @param bestStops: array to store the best stops found
*/
void brute_rec(Data *data, int64_t level, int64_t start, int64_t *currentStops,
               int64_t *bestCost, int64_t *bestStops) {

    if (level == data->numStops) {
        int64_t cost = calculate_full_cost(data, currentStops);
        if (*bestCost == INFINITE || cost < *bestCost) {
            *bestCost = cost;
            memcpy(bestStops, currentStops, data->numStops * sizeof(int64_t));
        }
        return;
    }

    for (int64_t i = start; i < data->numPeople; ++i) {
        currentStops[level] = data->dests[i];
        brute_rec(data, level+1, i, currentStops, bestCost, bestStops);
    }
}

int64_t elevate_brute(Data *data, Solution *solution, char printCheck) {
    int64_t *currentStops = malloc(data->numStops * sizeof(int64_t));
    int64_t *bestStops    = malloc(data->numStops * sizeof(int64_t));

    if (!currentStops || !bestStops) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    for (int64_t i = 0; i < data->numStops; ++i) currentStops[i] = INFINITE;

    int64_t bestCost = INFINITE;

    brute_rec(data, 0, 0, currentStops, &bestCost, bestStops);

    // Copy best stops to solution
    memcpy(solution->stops.list, bestStops, data->numStops * sizeof(int64_t));
    solution->cost = bestCost;

    // Free allocated memory
    free(currentStops);
    free(bestStops);

    // Remove duplicates in stops
    for (int i = 1; i < data->numStops; ++i) {
        if (solution->stops.list[i-1] == solution->stops.list[i])
            solution->stops.list[i-1] = 0;
    }

    // Print result if required
    if (printCheck)
        if (print(data, solution, 1) == 0) return 0;
        else return 1;
    else return 0; 
}
