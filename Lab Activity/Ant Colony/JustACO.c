/*
 * Ant Colony Optimization (ACO) for the Traveling Salesman Problem (TSP)
 *
 * Compile:  gcc aco_tsp.c -o aco_tsp -lm
 * Run:      ./aco_tsp
 *
 * How it works (good for your presentation):
 *  1. Each ant starts at a random city and builds a tour by repeatedly
 *     choosing the next unvisited city.
 *  2. The choice is probabilistic: cities with MORE pheromone (tau) and
 *     SHORTER distance (eta = 1/d) are mo	re likely to be picked.
 *         p(i->j) = (tau_ij^ALPHA * eta_ij^BETA) / sum over unvisited k
 *  3. After all ants finish, pheromone EVAPORATES on every edge.
 *  4. Each ant then DEPOSITS pheromone on the edges of its tour
 *     (shorter tour = more pheromone, Q / tour_length).
 *  5. Repeat for many iterations; good edges get reinforced.
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <float.h>

#define NUM_CITIES   20      /* number of cities                        */
#define NUM_ANTS     20      /* usually about equal to number of cities */
#define ITERATIONS   200     /* how many rounds the colony runs         */

	#define ALPHA        1.0     /* importance of pheromone                 */
	#define BETA         5.0     /* importance of distance (visibility)     */
	#define RHO          0.5     /* evaporation rate (0..1)                 */
	#define Q            100.0   /* pheromone deposit constant              */
	#define INIT_PHERO   1.0     /* starting pheromone on every edge        */

typedef struct {
    double x, y;
} City;

City   cities[NUM_CITIES];
double dist[NUM_CITIES][NUM_CITIES];
double pheromone[NUM_CITIES][NUM_CITIES];

typedef struct {
    int    tour[NUM_CITIES];
    int    visited[NUM_CITIES];
    double length;
} Ant;

Ant ants[NUM_ANTS];

int    best_tour[NUM_CITIES];
double best_length = DBL_MAX;

/* random double in [0, 1) */
double rand01(void) {
    return rand() / (RAND_MAX + 1.0);
}

/* generate random cities on a 100 x 100 grid */
void init_cities(void) {
    for (int i = 0; i < NUM_CITIES; i++) {
        cities[i].x = rand01() * 100.0;
        cities[i].y = rand01() * 100.0;
    }
}

/* compute the distance matrix (Euclidean) */
void init_distances(void) {
    for (int i = 0; i < NUM_CITIES; i++) {
        for (int j = 0; j < NUM_CITIES; j++) {
            double dx = cities[i].x - cities[j].x;
            double dy = cities[i].y - cities[j].y;
            dist[i][j] = sqrt(dx * dx + dy * dy);
        }
    }
}

void init_pheromone(void) {
    for (int i = 0; i < NUM_CITIES; i++)
        for (int j = 0; j < NUM_CITIES; j++)
            pheromone[i][j] = INIT_PHERO;
}

/* choose the next city for an ant using roulette-wheel selection */
int select_next_city(Ant *ant, int current) {
    double prob[NUM_CITIES];
    double total = 0.0;

    for (int j = 0; j < NUM_CITIES; j++) {
        if (ant->visited[j]) {
            prob[j] = 0.0;
        } else {
            double tau = pow(pheromone[current][j], ALPHA);
            double eta = pow(1.0 / dist[current][j], BETA);
            prob[j] = tau * eta;
            total += prob[j];
        }
    }

    /* spin the roulette wheel */
    double r = rand01() * total;
    double cumulative = 0.0;
    int last_valid = -1;

    for (int j = 0; j < NUM_CITIES; j++) {
        if (prob[j] > 0.0) {
            last_valid = j;
            cumulative += prob[j];
            if (cumulative >= r)
                return j;
        }
    }   
    return last_valid; /* safety fallback for rounding errors */
}

/* length of a complete tour (returns to the start city) */
double tour_length(int tour[]) {
    double len = 0.0;
    for (int i = 0; i < NUM_CITIES - 1; i++)
        len += dist[tour[i]][tour[i + 1]];
    len += dist[tour[NUM_CITIES - 1]][tour[0]];
    return len;
}

/* let one ant build a full tour */
void build_tour(Ant *ant) {
    for (int i = 0; i < NUM_CITIES; i++)
        ant->visited[i] = 0;

    int start = rand() % NUM_CITIES;
    ant->tour[0] = start;
    ant->visited[start] = 1;

    for (int step = 1; step < NUM_CITIES; step++) {
        int next = select_next_city(ant, ant->tour[step - 1]);
        ant->tour[step] = next;
        ant->visited[next] = 1;
    }
    ant->length = tour_length(ant->tour);
}

/* evaporate, then deposit pheromone from every ant */
void update_pheromone(void) {
    /* evaporation */
    for (int i = 0; i < NUM_CITIES; i++)
        for (int j = 0; j < NUM_CITIES; j++)
            pheromone[i][j] *= (1.0 - RHO);

    /* deposit: shorter tours leave more pheromone */
    for (int k = 0; k < NUM_ANTS; k++) {
        double deposit = Q / ants[k].length;
        for (int i = 0; i < NUM_CITIES; i++) {
            int from = ants[k].tour[i];
            int to   = ants[k].tour[(i + 1) % NUM_CITIES];
            pheromone[from][to] += deposit;
            pheromone[to][from] += deposit; /* symmetric TSP */
        }
    }
}

int main(void) {
    srand((unsigned) time(NULL));

    init_cities();
    init_distances();
    init_pheromone();

    printf("Ant Colony Optimization - Traveling Salesman Problem\n");
    printf("Cities: %d | Ants: %d | Iterations: %d\n\n",
           NUM_CITIES, NUM_ANTS, ITERATIONS);

    printf("City coordinates:\n");
    for (int i = 0; i < NUM_CITIES; i++)
        printf("  City %2d: (%6.2f, %6.2f)\n", i, cities[i].x, cities[i].y);
    printf("\n");

    for (int iter = 1; iter <= ITERATIONS; iter++) {
        /* every ant builds a tour */
        for (int k = 0; k < NUM_ANTS; k++) {
            build_tour(&ants[k]);

            /* remember the best tour found so far */
            if (ants[k].length < best_length) {
                best_length = ants[k].length;
                for (int i = 0; i < NUM_CITIES; i++)
                    best_tour[i] = ants[k].tour[i];
            }
        }x

        update_pheromone();

        if (iter % 20 == 0 || iter == 1)
            printf("Iteration %3d | Best length so far: %.2f\n", iter, best_length);
    }

    printf("\nBest tour found (length = %.2f):\n  ", best_length);
    for (int i = 0; i < NUM_CITIES; i++)
        printf("%d -> ", best_tour[i]);
    printf("%d\n", best_tour[0]);

    return 0;
}