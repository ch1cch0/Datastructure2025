#include <stdio.h>
#include <math.h>

int vec_abs (int v[2]);
void calc_pos (int pts[][2], int d[][2], int n, int t);

int main (){
    int n;
    scanf("%d", &n);
    int pts[n][2];  // 꼭짓점
    int t[5];       
    int d[n][2];       // 각 꼭짓점 사이의 거리

    //꼭짓점들의 좌표를 입력받음
    for (int i = 0; i < n; i++) {
        scanf("%d %d", &pts[i][0], &pts[i][1]);
    }

    //시점 5개를 입력받음
    for (int i = 0; i < 5; i++) {
        scanf("%d", &t[i]);
    }

    //입력받은 꼭짓점들 간의 거리를 계산해 2차원 배열 d[n][2]에 저장
    for (int i = 0; i < n; i++) {
        d[i][0] = pts[(i+1)%n][0] - pts[i][0];
        d[i][1] = pts[(i+1)%n][1] - pts[i][1];
    }

    //입력받은 정보들을 바탕으로 5개 시점의 위치를 계산하고 출력
    for(int i = 0; i < 5; i++){
        calc_pos (pts, d, n, (int)t[i]);
    }
}


//거리 벡터의 절댓값을 반환
int vec_abs (int v[2]) {
    if (v[0] == 0)
        if (v[1] > 0) return v[1];
        else return -v[1];
    else 
        if (v[0] > 0) return v[0];
        else return -v[0];
}

//t시점의 위치(t_pt[2])를 계산하고 출력함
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