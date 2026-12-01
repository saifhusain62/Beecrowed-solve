#include <stdio.h>

#define MAXN 100005

int arr[MAXN];
int tree[4 * MAXN];

// Normalize values to prevent integer overflow
int normalize(int x) {
    if (x > 0) return 1;
    if (x < 0) return -1;
    return 0;
}

// Build the Segment Tree
void build(int node, int start, int end) {
    if (start == end) {
        tree[node] = arr[start];
        return;
    }
    int mid = (start + end) / 2;
    build(2 * node, start, mid);
    build(2 * node + 1, mid + 1, end);
    tree[node] = tree[2 * node] * tree[2 * node + 1];
}

// Point Update: Change element at idx to val
void update(int node, int start, int end, int idx, int val) {
    if (start == end) {
        arr[idx] = val;
        tree[node] = val;
        return;
    }
    int mid = (start + end) / 2;
    if (idx <= mid) {
        update(2 * node, start, mid, idx, val);
    } else {
        update(2 * node + 1, mid + 1, end, idx, val);
    }
    tree[node] = tree[2 * node] * tree[2 * node + 1];
}

// Range Query: Product of elements from l to r
int query(int node, int start, int end, int l, int r) {
    if (r < start || end < l) {
        return 1; // Neutral element for multiplication
    }
    if (l <= start && end <= r) {
        return tree[node];
    }
    int mid = (start + end) / 2;
    int p1 = query(2 * node, start, mid, l, r);
    int p2 = query(2 * node + 1, mid + 1, end, l, r);
    return p1 * p2;
}

int main() {
    int n, k;
    while (scanf("%d %d", &n, &k) != EOF) {
        for (int i = 1; i <= n; i++) {
            int val;
            scanf("%d", &val);
            arr[i] = normalize(val);
        }

        build(1, 1, n);

        for (int i = 0; i < k; i++) {
            char cmd;
            int a, b;
            scanf(" %c %d %d", &cmd, &a, &b);

            if (cmd == 'C') {
                update(1, 1, n, a, normalize(b));
            } else if (cmd == 'P') {
                int res = query(1, 1, n, a, b);
                if (res > 0) printf("+");
                else if (res < 0) printf("-");
                else printf("0");
            }
        }
        printf("\n");
    }
    return 0;
}
