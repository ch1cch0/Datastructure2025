#include <stdio.h>
#include <math.h>

int vec_abs (int v[2]);
void set_dist (int d[][2], int pts[][2], int n);
void calc_pos (int pts[][2], int d[][2], int n, int t);

int main () {
    int n;
    scanf("%d", &n);
    int pts1[n][2];  // 꼭짓점
    int pts2[n][2];
    int t;       
    int d1[n][2];       // 각 꼭짓점 사이의 거리
    int d2[n][2];       // 2
    int half_d = 0;
    int total_d = 0;

    for (int i = 0; i < n; i++) {
        scanf("%d %d", &pts1[i][0], &pts1[i][1]);
    }

    for (int i = 0; i < n; i++) {
        pts2[i][0] = pts1[((n/2-i-1)+n)%n][0];
        pts2[i][1] = pts1[((n/2-i-1)+n)%n][1];
    }

    set_dist(d1, pts1, n);
    set_dist(d2, pts2, n);
    
    for (int i = 0; i < n/2; i++) {
        half_d += vec_abs(d1[i]);
    }
    for (int i = 0; i < n; i++) {
        total_d += vec_abs(d1[i]);
    }

    scanf("%d", &t);

    if (t%total_d+1 < half_d/2 || t%total_d > (half_d+total_d+1)/2){
        calc_pos(pts1, d1, n, t);
        calc_pos(pts2, d2, n, t);
    }
    else {
        calc_pos(pts2, d2, n, t);
        calc_pos(pts1, d1, n, t);
    }

}

int vec_abs (int v[2]) {
    if (v[0] == 0)
        if (v[1] > 0) return v[1];
        else return -v[1];
    else 
        if (v[0] > 0) return v[0];
        else return -v[0];
}

void set_dist (int d[][2], int pts[][2], int n){
    for (int i = 0; i < n; i++) {
        d[i][0] = pts[(i+1)%n][0] - pts[i][0];
        d[i][1] = pts[(i+1)%n][1] - pts[i][1];
    }
}

void calc_pos (int pts[][2], int d[][2], int n, int t) {
    int i;
    int t_pt[2];
    for (i = 0; t > vec_abs(d[i%n]); i++) {
        t -= vec_abs(d[i%n]);
    }
    
    int d_abs = vec_abs(d[i%n]);
    t_pt[0] = pts[i%n][0] + d[i%n][0] / d_abs * t;
    t_pt[1] = pts[i%n][1] + d[i%n][1] / d_abs * t;

    printf("%d %d\n", t_pt[0], t_pt[1]);
}