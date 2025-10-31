#include <iostream>
#include <vector>
#include <algorithm>
#include <iterator>
#include <string>

using namespace std;

int main() {
    std::vector<vector<int>> chairs;
    int n, k, num;
    char op;

    cin >> n >> k;

    void add_waiting(int num) {
        if (chairs.empty()) {
            chairs.push_back(vector<int>{num});
            return;
        }

        auto c_chair = chairs.front();
        for(; num < c_chair.front(); c_chair++) ;

        auto c_waiting = c_chair.front();
        for(; num < c_waiting)
    }

    void delete_waiting(int num) {
        
    }

    for (int i = 0; i < n; i++) {
        cin >> op >> num;
        if (op == '+') add_waiting(num);
        else delete_waiting(num);
    }

    print_list();
}
