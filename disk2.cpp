#include <iostream>
#include <list>
#include <string>
#include <vector>

using namespace std;

struct SpaceNode {
    bool isSpace;
    string fname;
    vector<int> usingSpace;
    SpaceNode(string n, vector<int> s) : isSpace(false), fname(n), usingSpace(s) {}
    SpaceNode(vector<int> s) : isSpace(true), usingSpace(s) {}
};

void f_write(string fname, int fvol, list<SpaceNode>& SpaceList) {
    int ssum = 0;
    auto cur_space = SpaceList.begin();

    for(;cur_space != SpaceList.end(); cur_space++) {
        if(cur_space->isSpace) {
            int spos = cur_space->usingSpace[0];
            int svol = cur_space->usingSpace[1] - spos;
            if(fvol <= svol) {
                SpaceList.insert(cur_space, SpaceNode(fname, {{spos, spos+fvol}}));
                if(fvol == svol) SpaceList.erase(cur_space);
                else cur_space->usingSpace[0] += fvol;
                return;
            }
            else ssum += svol;
        }
    }

    if(ssum >= fvol) {
        cur_space = SpaceList.begin();
        while(true) {
            if(cur_space->isSpace) {
                int spos = cur_space->usingSpace[0];
                int svol = cur_space->usingSpace[1] - spos;
                if(fvol < svol) {
                    SpaceList.insert(cur_space, SpaceNode(fname, {{spos, spos+fvol}}));
                    cur_space->usingSpace[0] += fvol;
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
            (*prev_space).usingSpace[1] = cur_space->usingSpace[1];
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
            cout << cur_space->usingSpace[0] << " ";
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
            int fvol = cur_space->usingSpace[1] - cur_space->usingSpace[0];
            cur_space->usingSpace[0] = cur_pointer;
            cur_space->usingSpace[1] = cur_pointer += fvol;
            cur_space++;
        }
    }

    SpaceList.push_back(SpaceNode({cur_pointer, V}));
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