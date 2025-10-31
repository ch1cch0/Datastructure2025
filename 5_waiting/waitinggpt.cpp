#include <bits/stdc++.h>
using namespace std;

/*
 * waiting.cpp
 * Implements the "대기실" problem.
 * Data structure: vector<vector<int>> benches (each bench sorted, global order preserved).
 * We maintain a companion vector<int> lasts to binary-search the bench by its last element.
 *
 * Insert(x):
 *   - Find first bench whose last >= x using lower_bound on lasts.
 *   - If none, use the last bench (append).
 *   - Insert x into the bench in sorted position (lower_bound).
 *   - If bench size becomes 2*k, split into two benches of size k each.
 *
 * Erase(x):
 *   - Find bench index via lower_bound on lasts.
 *   - If not found in that bench, do nothing (x not present).
 *   - Remove x. If bench becomes empty, erase the bench (compaction).
 *
 * Output: front element of each bench from front to back, each on its own line.
 */
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N, k;
    if (!(cin >> N >> k)) return 0;
    const int CAP = 2 * k;
    
    vector<vector<int>> benches;
    vector<int> lasts; // benches[i].back()
    
    auto bench_lower_bound_by_last = [&](int x)->int {
        // first index i with lasts[i] >= x; if none, returns lasts.size()
        return int(std::lower_bound(lasts.begin(), lasts.end(), x) - lasts.begin());
    };
    
    auto split_if_needed = [&](int i) {
        if ((int)benches[i].size() < CAP) return;
        // split benches[i] into two benches of size k (first k stay, last k move right after i)
        vector<int> second;
        second.reserve(k);
        // move last k elements to 'second'
        second.insert(second.begin(), benches[i].begin() + k, benches[i].end());
        benches[i].erase(benches[i].begin() + k, benches[i].end());
        // insert new bench after i
        benches.insert(benches.begin() + i + 1, std::move(second));
        // update lasts
        lasts[i] = benches[i].back();
        lasts.insert(lasts.begin() + i + 1, benches[i+1].back());
    };
    
    auto insert_value = [&](int x) {
        if (benches.empty()) {
            benches.push_back(vector<int>{x});
            lasts.push_back(x);
            return;
        }
        int idx = bench_lower_bound_by_last(x);
        if (idx == (int)benches.size()) idx = (int)benches.size() - 1; // place in the last bench
        // Insert x into benches[idx] keeping sorted order
        auto &b = benches[idx];
        auto it = std::lower_bound(b.begin(), b.end(), x);
        b.insert(it, x);
        // update lasts[idx]
        lasts[idx] = b.back();
        // split if size == 2k
        split_if_needed(idx);
    };
    
    auto erase_value = [&](int x) {
        if (benches.empty()) return;
        int idx = bench_lower_bound_by_last(x);
        if (idx == (int)benches.size()) return; // x greater than any last
        auto &b = benches[idx];
        auto it = std::lower_bound(b.begin(), b.end(), x);
        if (it == b.end() || *it != x) return; // not present
        b.erase(it);
        if (b.empty()) {
            benches.erase(benches.begin() + idx);
            lasts.erase(lasts.begin() + idx);
        } else {
            lasts[idx] = b.back();
        }
    };
    
    for (int i = 0; i < N; ++i) {
        char op;
        if (!(cin >> op)) break;
        int p;
        if (op == '+' || op == '-') {
            cin >> p;
        } else {
            // If input lines are like "+80" without whitespace
            // 'op' contains first character, rest of token is the number.
            string rest;
            rest.push_back(op);
            if (!(cin >> rest)) break;
            // Not expecting this format in judge; keep simple.
            continue;
        }
        if (op == '+') insert_value(p);
        else erase_value(p);
    }
    
    // Output the first element of each bench, from front to back.
    for (auto &b : benches) {
        if (!b.empty()) cout << b.front() << "\n";
    }
    return 0;
}
