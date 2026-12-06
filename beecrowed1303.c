#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    int points;
    int scored;
    int received;
} Team;

int compare(const void *a, const void *b) {
    Team *t1 = (Team *)a;
    Team *t2 = (Team *)b;

    // 1. Compare total tournament points (descending)
    if (t1->points != t2->points) {
        return t2->points - t1->points;
    }

    // 2. Compare basket average (descending)
    // If received == 0, average equals total points scored
    double avg1 = (t1->received == 0) ? (double)t1->scored : (double)t1->scored / t1->received;
    double avg2 = (t2->received == 0) ? (double)t2->scored : (double)t2->scored / t2->received;

    if (avg1 > avg2) return -1;
    if (avg1 < avg2) return 1;

    // 3. Compare total points scored (descending)
    if (t1->scored != t2->scored) {
        return t2->scored - t1->scored;
    }

    // 4. Compare registration ID (ascending)
    return t1->id - t2->id;
}

int main() {
    int n, instance = 1;
    int first = 1;

    while (scanf("%d", &n) == 1 && n != 0) {
        Team teams[105];
        memset(teams, 0, sizeof(teams));

        for (int i = 0; i < n; i++) {
            teams[i].id = i + 1;
        }

        int total_games = n * (n - 1) / 2;
        for (int i = 0; i < total_games; i++) {
            int x, y, z, w;
            scanf("%d %d %d %d", &x, &y, &z, &w);

            // Adjust to 0-based indexing
            teams[x - 1].scored += y;
            teams[x - 1].received += w;
            teams[z - 1].scored += w;
            teams[z - 1].received += y;

            if (y > w) {
                teams[x - 1].points += 2;
                teams[z - 1].points += 1;
            } else {
                teams[x - 1].points += 1;
                teams[z - 1].points += 2;
            }
        }

        qsort(teams, n, sizeof(Team), compare);

        // Print a blank line between test cases, avoiding trailing blank lines
        if (!first) {
            printf("\n");
        }
        first = 0;

        printf("Instancia %d\n", instance++);
        for (int i = 0; i < n; i++) {
            printf("%d%s", teams[i].id, (i == n - 1) ? "" : " ");
        }
        printf("\n");
    }

    return 0;
}
