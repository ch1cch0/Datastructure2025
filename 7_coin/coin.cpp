#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <algorithm>

using namespace std;

struct Node {
    double mn, mx;
    Node (double a=1e18, double b=-1e18) : mn(a), mx(b) {}
};

struct SegTree {
    int n;
    vector<Node> seg;

    SegTree(int n, const vector<double>& A) { build(1, 0, n-1, A); } 
    
    void build (int idx, int l, int r, const vector<double>& A) {
        if (idx == 1) seg.assign((int)A.size()*4, Node());
        if (l == r) {
            seg[idx] = Node(A[l], A[l]);
            return;
        }
        int mid = (l+r)/2;
        build (idx*2, l, mid, A);
        build (idx*2+1, mid+1, r, A);
        seg[idx].mn = min(seg[2*idx].mn, seg[2*idx+1].mn);
        seg[idx].mx = max(seg[2*idx].mx, seg[2*idx+1].mx);
    }

    Node query (int idx, int l, int r, int ql, int qr){
        if (ql > r || qr < l) return Node();
        if (ql <= l && qr >= r) return seg[idx];
        int mid = (l+r)/2;
        Node left = query (2*idx, l, mid, ql, qr);
        Node right = query (2*idx+1, mid+1, r, ql, qr);
        return Node (min(left.mn, right.mn), max(left.mx, right.mx));
    }
};

int main () {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ifstream fin("Pitcoin.txt");
    int N;
    fin >> N;

    vector<int> T;
    vector<double> P;

    for (int i = 0; i < N; i++) {
        int ti; double pi;
        fin >> ti >> pi;
        T.push_back(ti);
        P.push_back(pi);
    }
    fin.close();

    SegTree st(N, P);

    int M;
    cin >> M;
    cout << fixed << setprecision(3);

    auto prevIndex=[&](long long x){auto it=upper_bound(T.begin(),T.end(),(int)x);
    return it==T.begin()?0:(int)(it-T.begin()-1);};

    while (M--) {
        long long tB, tE;
        cin >> tB >> tE;
        
        int idxB = prevIndex(tB);
        int idxE = prevIndex(tE);
        if (idxB >= N) idxB = N-1;
        if (idxE >= N) idxE = N-1;

        Node res = st.query(1, 0, N-1, idxB, idxE);
        cout << res.mn << " " << res.mx << '\n';
    }

    return 0;
}