#include <stdio.h>
#include <string.h>

#define MAX 1005

int dp[MAX][MAX];
int cnt[MAX][MAX];
char s1[MAX], s2[MAX];

int max(int a, int b) {
    return (a > b) ? a : b;
}

int main() {
    int k;

    while (scanf("%d", &k) == 1 && k != 0) {
        scanf("%s %s", s1, s2);

        int n = strlen(s1);
        int m = strlen(s2);

        for (int i = 0; i <= n; i++) {
            dp[i][0] = 0;
            cnt[i][0] = 0;
        }
        for (int j = 0; j <= m; j++) {
            dp[0][j] = 0;
            cnt[0][j] = 0;
        }

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                // Standard LCS transition (skipping a character)
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);

                if (s1[i - 1] == s2[j - 1]) {
                    cnt[i][j] = cnt[i - 1][j - 1] + 1;
                } else {
                    cnt[i][j] = 0;
                }

                // If we have a common suffix of length >= k
                if (cnt[i][j] >= k) {
                    for (int c = k; c <= cnt[i][j]; c++) {
                        dp[i][j] = max(dp[i][j], dp[i - c][j - c] + c);
                    }
                }
            }
        }

        printf("%d\n", dp[n][m]);
    }

    return 0;
}
