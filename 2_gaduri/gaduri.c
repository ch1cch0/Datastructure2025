#include <stdio.h>
#include <math.h>
#define PI 3.14159265358979

int main() {
    int x1, y1, r1;
    int x2, y2, r2;

    float d1, d2, r;
    float l, a;

    scanf("%d %d %d", &x1, &y1, &r1);
    scanf("%d %d %d", &x2, &y2, &r2);

    if (r2 > r1) {
        int xt, yt, rt;
        xt = x1;
        yt = y1;
        rt = r1;

        x1 = x2;
        y1 = y2;
        r1 = r2;

        x2 = xt;
        y2 = yt;
        r2 = rt;
    }

    d1 = sqrt((pow(x1 - x2, 2) + pow(y1 - y2, 2)));
    d2 = sqrt(pow(d1, 2) - pow(r1 - r2, 2));
    r = asin(d2 / d1);

    l = 2 * d2 + 2 * r * r2 + 2 * (PI - r) * r1; 
    a = (r1 + r2) * d2 + r * pow(r2, 2) + (PI - r) * pow(r1, 2);

    printf("%d %d", (int)a, (int)l);
    return 0;
}