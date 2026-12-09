#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBS 3005
#define MAX_LEN 35

typedef struct {
    int left;
    int right;
    int has_reaction;
    int memo;
} Substance;

Substance subs[MAX_SUBS];
char names[MAX_SUBS][MAX_LEN];
int sub_count = 0;


int get_id(const char *name) {
    for (int i = 0; i < sub_count; i++) {
        if (strcmp(names[i], name) == 0) {
            return i;
        }
    }
    strcpy(names[sub_count], name);
    subs[sub_count].has_reaction = 0;
    subs[sub_count].memo = -1;
    return sub_count++;
}

int max(int a, int b) {
    return (a > b) ? a : b;
}

int min(int a, int b) {
    return (a < b) ? a : b;
}


int solve(int u) {
    
    if (!subs[u].has_reaction) {
        return 0;
    }
    if (subs[u].memo != -1) {
        return subs[u].memo;
    }

    int c1 = solve(subs[u].left);
    int c2 = solve(subs[u].right);
    int res;

    if (c1 == 0 && c2 == 0) {
       
        res = 1;
    } else if (c1 == 0 || c2 == 0) {
        
        res = max(c1, c2);
    } else {

        int opt1 = max(c1, c2 + 1);
        int opt2 = max(c2, c1 + 1);
        res = min(opt1, opt2);
    }

    return subs[u].memo = res;
}

int main() {
    int R;
    char a[MAX_LEN], plus[5], b[MAX_LEN], arrow[5], c[MAX_LEN];

    while (scanf("%d", &R) == 1 && R != 0) {
        sub_count = 0;
        int target = -1;

        for (int i = 0; i < R; i++) {
            scanf("%s %s %s %s %s", a, plus, b, arrow, c);
            int id_a = get_id(a);
            int id_b = get_id(b);
            int id_c = get_id(c);

            subs[id_c].left = id_a;
            subs[id_c].right = id_b;
            subs[id_c].has_reaction = 1;
            target = id_c; 
        }

        int ans = solve(target);
        printf("%s requires %d containers\n", names[target], ans);
    }

    return 0;
}
