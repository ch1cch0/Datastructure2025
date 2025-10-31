#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Cand {
    int grad, id, cote;
    Cand(int g, int i, int c) : grad(g), id(i), cote(c) {}
};

struct Univ {
    string code;
    vector<Cand> cands;
    Univ(string c, Cand f) {
        code = c;
        cands.push_back(f);
    }
};

vector<Univ> univs;

void new_cand(string grad, int id, int cote, int k) {
    
}

void pop(int first, int last) {

}

int main() {
    int N, k; //줄 수, 최저 지원자 기준

    string op; //operator
    int p1, p2; //parameter
    for (int i = 0; i < N; i++) {
        cin >> op >> p1 >> p2;
        if (op == "POP") pop(p1, p2);
        else new_cand(op, p1, p2, k);
    }
}