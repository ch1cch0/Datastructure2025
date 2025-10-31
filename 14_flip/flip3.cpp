#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void flip(vector<int>& pts, int pos) {
    auto it = find(pts.begin(), pts.end(), pos);
    if (it != pts.end()) pts.erase(it);  // 이미 있으면 제거 (짝이 맞음)
    else pts.push_back(pos);             // 없으면 추가 (새 경계)
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;
    vector<int> pts;

    for (int i = 0; i < K; i++) {
        int l, r; cin >> l >> r;
        flip(pts, l);
        if (r + 1 <= N) flip(pts, r + 1);
    }

    sort(pts.begin(), pts.end());

    int run = pts.size() / 2;
    int sum = 0;
    for (int i = 0; i < run; i++)
        sum += pts[2*i+1] - pts[2*i];

    cout << run << " " << sum;
}
