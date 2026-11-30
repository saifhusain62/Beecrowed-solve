#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int x;
    int y;
} Point;

int comparePoints(const void *a, const void *b) {
    Point *p1 = (Point *)a;
    Point *p2 = (Point *)b;
    if (p1->x != p2->x) {
        return (p1->x > p2->x) - (p1->x < p2->x);
    }
    return (p1->y > p2->y) - (p1->y < p2->y);
}

int main() {
    int n;
    while (scanf("%d", &n) != EOF) {
        if (n == 0) {
            printf("0\n");
            continue;
        }

        Point pts[1005];
        int cand_a[2010];
        int cand_count = 0;

        for (int i = 0; i < n; i++) {
            scanf("%d %d", &pts[i].x, &pts[i].y);
            cand_a[cand_count++] = pts[i].y - 1;
            cand_a[cand_count++] = pts[i].y + 1;
        }

        qsort(pts, n, sizeof(Point), comparePoints);

        int max_points = 1;

        for (int i = 0; i < cand_count; i++) {
            int a = cand_a[i];

            for (int start_dir = -1; start_dir <= 1; start_dir += 2) {
                int expected_y = a + start_dir;
                int dir = start_dir;
                int count = 0;
                int last_x = -2147483648; // Minimum 32-bit int

                for (int j = 0; j < n; j++) {
                    if (pts[j].y == expected_y && (count == 0 || pts[j].x > last_x)) {
                        count++;
                        last_x = pts[j].x;
                        dir = -dir;
                        expected_y = a + dir;
                    }
                }

                if (count > max_points) {
                    max_points = count;
                }
            }
        }

        printf("%d\n", max_points);
    }

    return 0;
}
