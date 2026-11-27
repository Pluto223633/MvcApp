/*
 * Ant Colony Optimization for the Traveling Salesman Problem (TSP)
 * C version that follows the structure and settings of the
 * GeeksforGeeks "Introduction to Ant Colony Optimization" example
 * (which is written in Python).
 *
 * Same 5-city distance matrix, same hyperparameters, same steps:
 *   1. Define distance matrix
 *   2. Set hyperparameters
 *   3. Initialize pheromone matrix (all 1s)
 *   4. Each ant builds a tour (probability from pheromone and distance)
 *   5. Track the global best path
 *   6. Evaporate pheromone
 *   7. Update pheromone (Q / distance on used edges)
 *   8. Print best path, best distance, and final pheromone matrix
 *
 * Compile:  gcc aco_tsp_gfg.c -o aco_tsp_gfg -lm
 * Run:      ./aco_tsp_gfg
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <float.h>

/* ---------- Step 2: Distance matrix ---------- */
#define N_CITIES 5

double distances[N_CITIES][N_CITIES] = {
    { 0,  2,  9, 10,  7},
    { 2,  0,  6,  4,  3},
    { 9,  6,  0,  8,  5},
    {10,  4,  8,  0,  6},
    { 7,  3,  5,  6,  0}
};

/* ---------- Step 3: Hyperparameters ---------- */
#define N_ANTS        10
#define N_ITERATIONS  50
#define ALPHA         1.0    /* pheromone importance */
#define BETA          2.0    /* distance importance  */
#define EVAPORATION   0.5    /* evaporation rate     */
#define Q             100.0  /* pheromone deposit    */

/* ---------- Step 4: Pheromone matrix ---------- */
double pheromone[N_CITIES][N_CITIES];

void init_pheromone(void) {
    for (int i = 0; i < N_CITIES; i++)
        for (int j = 0; j < N_CITIES; j++)
            pheromone[i][j] = 1.0;
}

/* random double in [0, 1) */
double rand01(void) {
    return rand() / (RAND_MAX + 1.0);
}

/* ---------- Step 5: Total distance of a tour ---------- */
double calculate_distance(int path[]) {
    double total = 0.0;
    for (int i = 0; i < N_CITIES - 1; i++)
        total += distances[path[i]][path[i + 1]];
    total += distances[path[N_CITIES - 1]][path[0]]; /* back to start */
    return total;
}

/* pick next city using roulette-wheel selection */
int choose_next_city(int current, int visited[]) {
    double prob[N_CITIES];
    double sum = 0.0;

    for (int city = 0; city < N_CITIES; city++) {
        if (!visited[city]) {
            double tau = pow(pheromone[current][city], ALPHA);
            double eta = pow(1.0 / distances[current][city], BETA);
            prob[city] = tau * eta;
            sum += prob[city];
        } else {
            prob[city] = 0.0;
        }	
    }

    double r = rand01() * sum;
    double cumulative = 0.0;
    int last = -1;

    for (int city = 0; city < N_CITIES; city++) {
        if (prob[city] > 0.0) {
            last = city;
            cumulative += prob[city];
            if (cumulative >= r)
                return city;
        }
    }
    return last; /* fallback for rounding error */
}

int main(void) {
    srand((unsigned) time(NULL));

    init_pheromone();

    /* ---------- Step 6: Global best tracking ---------- */
    double global_best_distance = DBL_MAX;
    int    global_best_path[N_CITIES];

    /* storage for all ants of one iteration */
    int    all_paths[N_ANTS][N_CITIES];
    double all_distances[N_ANTS];

    /* ---------- Step 7: Optimization process ---------- */
    for (int iteration = 0; iteration < N_ITERATIONS; iteration++) {

        for (int ant = 0; ant < N_ANTS; ant++) {
            int visited[N_CITIES] = {0};
            int count = 0;

            /* start at a random city */
            int start = rand() % N_CITIES;
            all_paths[ant][count++] = start;
            visited[start] = 1;

            /* build the rest of the tour */
            while (count < N_CITIES) {
                int current = all_paths[ant][count - 1];
                int next = choose_next_city(current, visited);
                all_paths[ant][count++] = next;
                visited[next] = 1;
            }

            all_distances[ant] = calculate_distance(all_paths[ant]);

            if (all_distances[ant] < global_best_distance) {
                global_best_distance = all_distances[ant];
                for (int i = 0; i < N_CITIES; i++)
                    global_best_path[i] = all_paths[ant][i];
            }
        }

        /* ---------- Step 8: Evaporation ---------- */
        for (int i = 0; i < N_CITIES; i++)
            for (int j = 0; j < N_CITIES; j++)
                pheromone[i][j] *= (1.0 - EVAPORATION);

        /* ---------- Step 9: Pheromone update ---------- */
        for (int ant = 0; ant < N_ANTS; ant++) {
            double deposit = Q / all_distances[ant];
            for (int i = 0; i < N_CITIES - 1; i++) {
                int a = all_paths[ant][i];
                int b = all_paths[ant][i + 1];
                pheromone[a][b] += deposit;
                pheromone[b][a] += deposit;
            }
            /* closing edge: last city back to first */
            int last  = all_paths[ant][N_CITIES - 1];
            int first = all_paths[ant][0];
            pheromone[last][first] += deposit;
            pheromone[first][last] += deposit;
        }
    }

    /* ---------- Step 10: Final result ---------- */
    printf("Best Path: [");
    for (int i = 0; i < N_CITIES; i++)
        printf("%d%s", global_best_path[i], i < N_CITIES - 1 ? ", " : "");
    printf("]\n");
    printf("Best Distance: %.0f\n\n", global_best_distance);

    /* ---------- Step 11: Final pheromone matrix ---------- */
    printf("Final Pheromone Matrix:\n");
    for (int i = 0; i < N_CITIES; i++) {
        for (int j = 0; j < N_CITIES; j++)
            printf("%8.2f", pheromone[i][j]);
        printf("\n");
    }

    return 0;
}