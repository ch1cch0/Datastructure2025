#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <utility>

using namespace std;

struct Applicant {
    string grad;
    int id, cote;
};

int k;

bool cmpInside(const pair<int,int>& a, const pair<int,int>& b) {
    if (a.first != b.first) return a.first > b.first; // cote desc
    return a.second > b.second; // id desc
}

bool cmpGrad(const pair<string, vector<pair<int,int>>>& a,
             const pair<string, vector<pair<int,int>>>& b) {
    if (a.second.size() != b.second.size()) 
        return a.second.size() > b.second.size();
    int sumA = 0, sumB = 0;
    for (auto &x : a.second) sumA += x.first;
    for (auto &x : b.second) sumB += x.first;
    if (sumA != sumB) return sumA > sumB;
    return a.first < b.first; // stable by code
}

vector<int> getOrder(map<string, vector<pair<int,int>>>& db) {
    vector<pair<string, vector<pair<int,int>>>> grads;
    for (auto &x : db)
        if ((int)x.second.size() >= k) grads.push_back(x);
    if (grads.empty()) return {};

    sort(grads.begin(), grads.end(), cmpGrad);
    vector<int> result;
    size_t maxLen = 0;
    for (auto &g : grads) maxLen = max(maxLen, g.second.size());

    for (size_t rank = 0; rank < maxLen; rank++) {
        for (auto &g : grads) {
            if (rank < g.second.size()) 
                result.push_back(g.second[rank].second);
        }
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N; 
    cin >> N >> k;
    map<string, vector<pair<int,int>>> db;

    for (int i = 0; i < N; i++) {
        string s; cin >> s;
        if (s == "END") break;

        if (s == "POP") {
            int p, q; cin >> p >> q;
            auto order = getOrder(db);
            if (order.empty()) continue;

            vector<int> selected;
            for (int idx = p - 1; idx < q && idx < (int)order.size(); idx++)
                selected.push_back(order[idx]);

            for (auto id : selected) cout << id << " ";
            if (!selected.empty()) cout << "\n";

            // remove selected
            for (auto id : selected) {
                for (auto &x : db) {
                    auto &v = x.second;
                    auto it = find_if(v.begin(), v.end(),
                                      [&](auto &p){ return p.second == id; });
                    if (it != v.end()) {
                        v.erase(it);
                        break;
                    }
                }
            }
        } else {
            // GRAD ID COTE
            string grad = s;
            int id, cote; cin >> id >> cote;
            db[grad].push_back({cote, id});
            sort(db[grad].begin(), db[grad].end(), cmpInside);
        }
    }
}
