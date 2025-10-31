#include <iostream>
#include <vector>
#include <stack>

using namespace std;

int safe_top(const stack<int>& s) {
    return s.empty() ? -1 : s.top();
}

void order(vector<stack<int>>& yards) {
    while(true) {
        int pop_target = 0;
        int push_target = 0;
        for(int i = 0; i < yards.size(); i++) {
            int pops = yards[pop_target].size(); //pop_target size
            int popt = safe_top(yards[pop_target]); //pop_target top
            int pushs = yards[push_target].size(); //push_target size
            int curs = yards[i].size(); //current size
            int curt = safe_top(yards[i]); //current top

            if(curs > pops || (curs == pops && curt > popt)) pop_target = i;
            if(curs < pushs) push_target = i;
        }
        if(yards[pop_target].size() - yards[push_target].size() <= 1) return;
        else {
            yards[push_target].push(yards[pop_target].top());
            yards[pop_target].pop();
        }
    }
}

void print_yards(vector<stack<int>>& yards) {
    for(stack<int> i : yards) {
        stack<int> tmp;
        while(!i.empty()) {
            tmp.push(i.top());
            i.pop();
        }
        while(!tmp.empty()) {
            cout << tmp.top() << " ";
            tmp.pop();
        }
        cout << "\n";
    }
}

int main() {
    int N, k;
    vector<stack<int>> yards;
    cin >> N;

    for(int i = 0; i < N; i++) {
        cin >> k;
        int container;
        stack<int> yard;
        for(int j = 0; j < k; j++) {
            cin >> container;
            yard.push(container);
        }
        yards.push_back(yard);
    }

    order(yards);
    print_yards(yards);
}