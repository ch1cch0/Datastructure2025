#include <iostream>
#include <stack>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <algorithm>
#include <numeric>
#include <iomanip>

using namespace std;

map<char, vector<string>> funcs;
vector<string> executed;
set<string> visitedPath;

bool isFunc(const string &s) {
    return s.size() == 1 && isupper(s[0]);
}

void run(char funcName, set<char> callTrace) {
    if (callTrace.count(funcName)) {
        throw runtime_error("DEADLOCK");
    }
    callTrace.insert(funcName);

    auto &body = funcs[funcName];
    for (auto &token : body) {
        if (token == "$") return;
        if (isFunc(token)) {
            run(token[0], callTrace);
        } else {
            executed.push_back(string(1, funcName) + "-" + token);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long long k1, k2;
    cin >> N >> k1 >> k2;

    for (int i = 0; i < N; i++) {
        char name;
        cin >> name;
        string token;
        while (cin >> token) {
            funcs[name].push_back(token);
            if (token == "$") break;
        }
    }

    try {
        run('M', {});
    } catch (runtime_error &e) {
        cout << "DEADLOCK\n";
        return 0;
    }

    auto getResult = [&](long long k) -> string {
        long long idx = (k > 0 ? k - 1 : (long long)executed.size() + k);
        if (idx < 0 || idx >= (long long)executed.size()) return "NONE";
        return executed[idx];
    };

    cout << getResult(k1) << "\n" << getResult(k2) << "\n";
}
