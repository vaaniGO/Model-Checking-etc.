The maximum mean cycle problem is, given a graph, find the cycle with the maximum mean weight i.e. (weight of cycle)/(no. of edges). This is used in Mean Payoff Games. Consider a weighted graph where one player has an infinite play and wants to maximise mean payoff. Eventually, the infinite play on a finite graph must get stuck in a cycle. We want the game to be stuck in the cycle with the best mean payoff to optimise the overall mean payoff (mean payoff is prefex independent, it only depends on tail behaviour). 

In general, the number of cycles can be exponential so using a brute force algorithm (like a DFS while tracking the max) is not feasible. The current best known algorithm is Karp's algorithm which is a dynamic programming algorithm. 

Pick an arbitray source vertex s. 

Let $D_k(v)$ denote the maximum weight walk from s to v of exactly k edges. 
Note that $D_n(v)$ would have to repeat a vertex, indicating a cycle. 
Also, $D_0(s) = 0$ and $D_0(v) = - \infin \forall v ≠ s$. 

Now, we compute the following: 
$ \max_{v} min_{0 <= k < n} [\frac{D_n(v) - D_k(v)}{n-k}]$. This gives us the maximum mean weight of a cycle. 

