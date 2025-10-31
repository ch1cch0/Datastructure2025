#include <iostream>
#include <list>
using namespace std;

struct Node {
    int l, r;           // [l, r] inclusive
    Node(int _l, int _r) : l(_l), r(_r) {}
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;
    list<Node> L;

    auto toggle = [&](int s, int e) {
        for (auto it = L.begin(); it != L.end(); ) {
            if (e < it->l - 1) break;
            if (s > it->r + 1) { ++it; continue; }

            // 구간이 겹치는 경우
            s = min(s, it->l);
            e = max(e, it->r);
            it = L.erase(it);
        }

        // 겹치는 구간들을 제거한 후, 겹친 부분만 빼기 (XOR)
        // 단, 겹치는 부분이 없으면 그대로 추가
        // 새로 삽입 시 기존과 겹치지 않도록 유지
        bool removed = false;
        for (auto it = L.begin(); it != L.end(); ++it) {
            if (it->l == s && it->r == e) {
                L.erase(it);
                removed = true;
                break;
            }
        }
        if (!removed) L.emplace_back(s, e);

        // 정렬 및 병합
        L.sort([](const Node &a, const Node &b){ return a.l < b.l; });
        for (auto it = L.begin(); it != L.end(); ) {
            auto nxt = next(it);
            if (nxt != L.end() && it->r + 1 >= nxt->l) {
                it->r = max(it->r, nxt->r);
                L.erase(nxt);
            } else ++it;
        }
    };

    for (int i = 0; i < K; ++i) {
        int s, e;
        cin >> s >> e;
        toggle(s, e);
    }

    int run = L.size();
    int ones = 0;
    for (auto &n : L) ones += (n.r - n.l + 1);

    cout << run << " " << ones << "\n";
}
