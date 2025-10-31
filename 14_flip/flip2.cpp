#include <iostream>
#include <list>

using namespace std;

void flip(list<int>& str, int begin, int end) {
    auto cur = str.begin();
    for(int i = 0; i < begin; i++) cur++;
    for(int i = begin; i <= end; i++) {
        if(*cur == 0) *cur = 1;
        else *cur = 0;
        cur++;
    }
}

int run(list<int>& str) {
    auto cur = str.begin();
    int run = 0;
    int prev = 0;
    while(cur != str.end()) {
        if(prev == 0 && *cur == 1) run++;
        prev = *cur;
        cur++;
    }

    return run;
}

int num(list<int>& str) {
    auto cur = str.begin();
    int num = 0;
    while(cur != str.end()) {
        if(*cur == 1) num++;
        cur++;
    }

    return num;
}

int main() {
    int N, k;
    int begin, end;
    
    cin >> N >> k;
    list<int> str(N);

    for(int i = 0; i < k; i++) {
        cin >> begin >> end;
        flip(str, begin, end);
    }

    int r = run(str);
    int n = num(str);

    cout << r << " " << n;
}