#ifndef ELEVATE_H
#define ELEVATE_H

// Constants for infinite cost and uncomputed state
#define INFINITE  (-1)
#define UNCOMPUTED (-2)

#include <stdint.h>

/*
    Data structure to hold the input data
    dests: array of destination floors for each person
    numPeople: number of people
    numStops: number of stops the lift will make
*/
typedef struct {
    int64_t *dests;
    int64_t numPeople;
    int64_t numStops;
} Data;

/*
    Solution structure to hold the result
    cost: minimum cost of the lift operation
    stops: either the last stop (for recurse and memoization) or
           the list of stops (for brute force and dp)
*/
typedef struct {
    int64_t cost;
    // Here there is no need for a check because brute force and dp use the list
    // where the recurse and memoization use the last
    union {
        int64_t last;
        int64_t *list;
    } stops;
} Solution;

// Enumeration for the different modes of operation
typedef enum {
    MODE_RECURSE = 0,
    MODE_BRUTE = 1,
    MODE_MEMOIZE = 2,
    MODE_DP = 3
} Mode;

/*
    Function to print the solution based on the mode
    @param data: pointer to the input data
    @param solution: pointer to the solution
    @param mode: mode of operation
    @return returns: 0 on success, 1 on failure
*/
static inline int64_t print(Data *data, Solution *solution, Mode mode) {
    if (data->numStops == 0) printf("No lift stops\n"); 
    else switch (mode) {
        case MODE_RECURSE:
        case MODE_MEMOIZE:
            printf("Last stop at floor: %li\n", solution->stops.last);
            break;
        case MODE_BRUTE:
        case MODE_DP:
            printf("Lift stops are: ");
            for (int64_t i = 0; i < data->numStops; ++i) {
                if (solution->stops.list[i] != 0) {
                    printf("%li ", solution->stops.list[i]);
                }
            }
            printf("\n");
            break;
        default:
            fprintf(stderr, "Invalid mode\n");
            return 1;
    }
    printf("The minimum cost is: %li\n", solution->cost);
    return 0;
}

/*
    Function to compute the minimum cost using recursion
    @param data: pointer to the input data
    @param solution: pointer to the solution
    @param printCheck: if set to 1, prints intermediate checks
    @return the minimum cost as int64_t.
*/
int64_t elevate_recurse(Data *data, Solution *solution, char printCheck);

/*
    Function to compute the minimum cost using brute force
    @param data: pointer to the input data
    @param solution: pointer to the solution
    @param printCheck: if set to 1, prints intermediate checks
    @return the minimum cost as int64_t.
*/
int64_t elevate_brute(Data *data, Solution *solution, char printCheck);

/*
    Function to compute the minimum cost using memoization
    @param data: pointer to the input data
    @param solution: pointer to the solution
    @param printCheck: if set to 1, prints intermediate checks
    @return the minimum cost as int64_t.
*/
int64_t elevate_memoize(Data *data, Solution *solution, char printCheck);

/*
    Function to compute the minimum cost using dynamic programming
    @param data: pointer to the input data
    @param solution: pointer to the solution
    @param printCheck: if set to 1, prints intermediate checks
    @return the minimum cost as int64_t.
*/
int64_t elevate_dp(Data *data, Solution *solution, char printCheck, char debug);

#endif
