#include <stdio.h>
#include <string.h>

typedef struct {
    char name[55];
    double price;
} Product;

int main() {
    int n, m, p, qty;
    char buy_name[55];
    
    // Read number of test cases
    if (scanf("%d", &n) != 1) return 0;

    while (n--) {
        // Read number of available products
        scanf("%d", &m);
        Product items[m];

        for (int i = 0; i < m; i++) {
            scanf("%s %lf", items[i].name, &items[i].price);
        }

        // Read number of items to buy
        scanf("%d", &p);
        double total = 0.0;

        for (int i = 0; i < p; i++) {
            scanf("%s %d", buy_name, &qty);
            
            // Match item name and add to total
            for (int j = 0; j < m; j++) {
                if (strcmp(buy_name, items[j].name) == 0) {
                    total += items[j].price * qty;
                    break;
                }
            }
        }

        printf("R$ %.2lf\n", total);
    }

    return 0;
}
