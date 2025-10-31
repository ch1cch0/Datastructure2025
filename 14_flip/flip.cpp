#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void flip(vector<unsigned long long>& v, unsigned long long n) {
    if(count(v.begin(), v.end(), n)) v.erase(find(v.begin(), v.end(), n));
    else v.push_back(n);
}

int main() {
    unsigned long long N, k;
    unsigned long long begin, end;

    cin >> N >> k;
    vector<unsigned long long> c_points;

    for(unsigned long long i = 0; i < k; i++) {
        cin >> begin >> end;
        flip(c_points, begin);
        if(end + 1 != N) flip(c_points, end + 1);
    }
    flip(c_points, N);
    sort(c_points.begin(), c_points.end());

    unsigned long long run_1 = (c_points.end() - c_points.begin()) / 2;
    unsigned long long num_1 = 0;
    
    for(unsigned long long i = 0; i < run_1; i++) num_1 += c_points[2*i+1] - c_points[2*i];

    cout << run_1 << " " << num_1;
}