#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

int n = 10;
int **graph, **dp;

void init_graph() {
  graph = malloc(sizeof(int *) * n);
  for (int i = 0; i < n; i++) {
    graph[i] = calloc(n, sizeof(int)); // each row gets its own buffer
  }
}

void init_dp() {
  dp = malloc(sizeof(int *) * (n + 1));
  for (int i = 0; i <= n; i++) {
    dp[i] = calloc(n, sizeof(int)); // each row gets its own buffer
  }
}

// let's plant 2 cycles for now -> one with m.w. = 3, one with m.w. = 5

void plant_cycle(int start, int length, int weight) {
  int prev = start;
  for (int i = 0; i < length; i++) {
    graph[prev % n][(prev + 1) % n] = weight;
    prev++;
  }
  // close the cycle: connect the last vertex back to start
  graph[prev % n][start % n] = weight;
}

void fill_graph() {
  plant_cycle(0, abs(n - 5), 3);
  plant_cycle(0, abs(n - 7), 5);

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      if (graph[i][j] != 0) {
        graph[i][j] = random() % 9 + 1; // 1..9, never 0 (would erase the edge)
      }
    }
  }
}

// dp[x][y] = length x, vertex y
// so we start filling row-wise

int find_cycle() {

  // Karp's algorithm: initialise dp[0][v] = 0 for all v
  // (equivalent to a virtual source connected to every vertex with weight 0)
  for (int i = 0; i <= n; i++) {
    for (int j = 0; j < n; j++) {
      dp[i][j] = INT_MIN;
    }
  }
  for (int v = 0; v < n; v++)
    dp[0][v] = 0;

  for (int i = 1; i <= n; i++) {  // iterate over all distances starting from 1
    for (int j = 0; j < n; j++) { // iterate over all vertices
      int max = INT_MIN;

      for (int k = 0; k < n; k++) { // iterate over all vertices
        int val = INT_MIN;

        if (graph[k][j] != 0 && dp[i - 1][k] != INT_MIN) {
          val = graph[k][j] + dp[i - 1][k];
          if (val > max)
            max = val;
        }
      }

      dp[i][j] = max;
    }
  }

  int max = INT_MIN;
  int min = INT_MAX;

  for (int i = 0; i < n; i++) { // max over v
    min = INT_MAX;

    for (int k = 0; k < n; k++) { // min over k (k != n to avoid div-by-zero)
      if (dp[n][i] == INT_MIN || dp[k][i] == INT_MIN)
        continue; // skip unreachable paths
      int value = (dp[n][i] - dp[k][i]) / (n - k);
      if (value < min)
        min = value;
    }

    if (min != INT_MAX &&
        min > max) // skip vertices where no path reached dp[n]
      max = min;
  }

  return max;
}

int main() {
  init_graph();
  init_dp();
  fill_graph();
  printf("The max. mean cycle is: %d. \n", find_cycle());
  return 0;
}
