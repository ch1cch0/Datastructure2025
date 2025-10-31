#include <iostream>
#include <list>
#include <string>
#include <vector>
#include <iterator>

using namespace std;

struct SpaceNode {
    bool isSpace;
    string fname;
    int begin;
    int vol;
    SpaceNode(string n, int b, int v) : isSpace(false), fname(n), begin(b), vol(v) {}
    SpaceNode(int b, int v) : isSpace(true), begin(b), vol(v) {}
};

void f_write(string fname, int fvol, list<SpaceNode>& SpaceList) {
    int ssum = 0;
    auto cur_space = SpaceList.begin();

    for(SpaceNode i : SpaceList) if(i.fname == fname) {
        cout << "error\n";
        return;
    }

    for(;cur_space != SpaceList.end(); cur_space++) {
        if(cur_space->isSpace) {
            int svol = cur_space->vol;
            if(fvol <= svol) {
                SpaceList.insert(cur_space, SpaceNode(fname, cur_space->begin, fvol));
                if(fvol == svol) SpaceList.erase(cur_space);
                else {
                    cur_space->begin += fvol;
                    cur_space->vol -= fvol;
                }
                return;
            }
            else ssum += svol;
        }
    }

    if(ssum >= fvol) {
        cur_space = SpaceList.begin();
        while(true) {
            if(cur_space->isSpace) {
                int svol = cur_space->vol;
                if(fvol < svol) {
                    SpaceList.insert(cur_space, SpaceNode(fname, cur_space->begin, fvol));
                    cur_space->begin += fvol;
                    return;
                }
                else {
                    cur_space->isSpace = false;
                    cur_space->fname = fname;
                    fvol -= svol;
                    if(fvol == 0) return;
                }
            }
            cur_space++;
        }
    }
    else cout << "diskfull\n";
}

void f_delete(string fname, list<SpaceNode>& SpaceList) {
    bool error = true;
    auto cur_space = SpaceList.begin();
    for(; cur_space != SpaceList.end(); cur_space++) {
        if(!cur_space->isSpace && cur_space->fname == fname) {
            cur_space->isSpace = true;
            cur_space->fname = "";
            error = false;
        }
    }

    cur_space = SpaceList.begin();
    auto prev_space = cur_space++;
    while(cur_space != SpaceList.end()) {
        if((*prev_space).isSpace && cur_space->isSpace) {
            (*prev_space).vol += cur_space->vol;
            SpaceList.erase(cur_space++);
        }
        else {
            prev_space = cur_space;
            cur_space++;
        }
    }

    if(error) cout << "error\n";
}

void f_show(string fname, list<SpaceNode>& SpaceList) {
    auto cur_space = SpaceList.begin();
    bool error = true;
    for(; cur_space != SpaceList.end(); cur_space++) {
        if(!cur_space->isSpace && cur_space->fname == fname) {
            cout << cur_space->begin << " ";
            error = false;
        }
    }

    if(error) cout << "error";
    cout << "\n";
}

void compact(list<SpaceNode>& SpaceList, int V) {
    auto cur_space = SpaceList.begin();
    int cur_pointer = 0;

    while(cur_space != SpaceList.end()) {
        if(cur_space->isSpace) {
            SpaceList.erase(cur_space++);
        }
        else {
            cur_space->begin = cur_pointer;
            cur_pointer += cur_space->vol;
            if(!prev(cur_space)->isSpace && prev(cur_space)->fname == cur_space->fname) {
                prev(cur_space)->vol += cur_space->vol;
                SpaceList.erase(cur_space++);
            }
            else cur_space++;
        }
    }

    SpaceList.push_back(SpaceNode({cur_pointer, V - cur_pointer}));
}


int main() {
    list<SpaceNode> SpaceList;

    int V;
    cin >> V;
    SpaceList.push_back(SpaceNode({0, V}));

    string op, fname;
    int fvol;

    while(true) {
        cin >> op;
        if(op == "write") {
            cin >> fname >> fvol;
            f_write(fname, fvol, SpaceList);
        }
        else if(op == "delete") {
            cin >> fname;
            f_delete(fname, SpaceList);
        }
        else if(op == "show") {
            cin >> fname;
            f_show(fname, SpaceList);
        }
        else if(op == "compact") {
            compact(SpaceList, V);
        }
        else break;
    }
}