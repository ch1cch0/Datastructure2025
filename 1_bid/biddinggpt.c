#include <stdio.h>
#include <string.h>

#define MAXN 10000
#define NAMELEN 16

typedef struct {
    char name[NAMELEN];
    int price;
} Bid;

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;

    Bid bids[MAXN];
    int count[10001] = {0}; // 가격 빈도 (1 ~ 10000)

    for (int i = 0; i < N; i++) {
        scanf("%s %d", bids[i].name, &bids[i].price);
        count[bids[i].price]++;
    }

    // 최고 유일가 찾기
    int top_unique = -1;
    for (int p = 10000; p >= 1; p--) {
        if (count[p] == 1) {
            top_unique = p;
            break;
        }
    }

    if (top_unique == -1) {
        printf("NONE\n");
        return 0;
    }

    // 해당 가격을 낸 사람 출력
    for (int i = 0; i < N; i++) {
        if (bids[i].price == top_unique) {
            printf("%s\n", bids[i].name);
            break;
        }
    }

    return 0;
}