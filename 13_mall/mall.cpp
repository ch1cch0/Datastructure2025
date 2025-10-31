#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct waiting {
    int u;
    float w;
    waiting (int a, float b) : u(a), w(b) {}
};

int main() {
    int N, k;
    cin >> N >> k;

    vector<int> w_time(k);
    vector<waiting> waitings;

    int u, w;
    for(int i = 0; i < N; i++) {
        cin >> u >> w;
        auto min_it = min_element(w_time.begin(), w_time.end());
        *min_it += w;
        waitings.push_back(waiting(u, *min_it - 0.1 * (min_it - w_time.begin())));
    }

    sort(waitings.begin(), waitings.end(), [](const waiting& a, const waiting& b) {
        return a.w < b.w;
    });

    for(waiting i : waitings) {
        cout << i.u << "\n";
    }
}