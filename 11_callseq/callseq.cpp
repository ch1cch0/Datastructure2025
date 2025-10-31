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

bool is_func(string stat) {
    return stat.size() == 1 && stat[0] >= 'A' && stat[0] <= 'Z';
}

void call_func(string cur_func, stack<string> func, stack<vector<string>>& working_stack) {
    while(!func.empty()) {
        working_stack.push({cur_func, func.top()});
        func.pop();
    }
}

vector<string> generate_stat_seq(map<string, stack<string>> funcs) {
    vector<string> stat_seq;
    stack<vector<string>> working_stack;
    vector<string> func_stack;
    string cur_func = "M";
    call_func(cur_func, funcs["M"], working_stack);

    while(!working_stack.empty()) {
        string cur_func = working_stack.top()[0];
        string cur_stat = working_stack.top()[1];
        if(is_func(cur_stat)) {
            if(find(func_stack.begin(), func_stack.end(), cur_stat) != func_stack.end()) {
                cout << "DEAELOCK";
                exit(0);
            }
            func_stack.push_back(cur_stat);
            working_stack.pop();
            cur_func = cur_stat;
            call_func(cur_func, funcs[cur_stat], working_stack);
        }
        else if(cur_stat == "$") {
            working_stack.pop();
            if(cur_func != "M") {
                func_stack.pop_back();
                cur_func = func_stack.back();
            }
        }
        else {
            stat_seq.push_back(cur_func + "-" + cur_stat);
            working_stack.pop();
        }
    }

    return stat_seq;
}

void print_cur_stat(const vector<string>& stat_seq, int index) {
    int s = stat_seq.size();
    if(index >= s || index < -s) cout << "NONE\n";
    else if(index >= 0) cout << stat_seq[index - 1] << "\n";
    else cout << stat_seq[s + index] << "\n";
    return;
}

int main() {
    int N, k1, k2;
    cin >> N >> k1 >> k2;

    map<string, stack<string>> funcs;
    for(int i = 0; i < N; i++) {
        string func_name;
        string stat;
        stack<string> func;

        cin >> func_name;
        while(true) {
            cin >> stat;
            func.push(stat);
            if(stat == "$") break;
        }
        funcs[func_name] = func;
    }

    vector<string> stat_seq = generate_stat_seq(funcs);
    print_cur_stat(stat_seq, k1);
    print_cur_stat(stat_seq, k2);
    return 0;
}