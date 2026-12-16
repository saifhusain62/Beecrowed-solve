#include <stdio.h>
#include <string.h>

int adj[26][26];
int visited[26];
int component[26];
int V, E;

void dfs(int u) {
    visited[u] = 1;
    component[u] = 1; // Mark vertex as part of the current component

    for (int v = 0; v < V; v++) {
        if (adj[u][v] && !visited[v]) {
            dfs(v);
        }
    }
}

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;

    for (int caseNum = 1; caseNum <= N; caseNum++) {
        scanf("%d %d", &V, &E);

        // Reset adjacency matrix and visited array for each test case
        memset(adj, 0, sizeof(adj));
        memset(visited, 0, sizeof(visited));

        char u_char, v_char;
        for (int i = 0; i < E; i++) {
            scanf(" %c %c", &u_char, &v_char);
            int u = u_char - 'a';
            int v = v_char - 'a';
            adj[u][v] = 1;
            adj[v][u] = 1; // Undirected graph
        }

        printf("Case #%d:\n", caseNum);

        int totalComponents = 0;
        for (int i = 0; i < V; i++) {
            if (!visited[i]) {
                totalComponents++;
                memset(component, 0, sizeof(component));
                
                dfs(i);

                // Iterating 0 to V-1 naturally prints vertices in alphabetical order
                for (int j = 0; j < V; j++) {
                    if (component[j]) {
                        printf("%c,", j + 'a');
                    }
                }
                printf("\n");
            }
        }

        printf("%d connected components\n\n", totalComponents);
    }

    return 0;
}
