#include <iostream>
#include <list>
using namespace std;

struct B{ string n; int s,z,f; };
list<B> D; int V;

static const char* ERR="error\n";
static const char* FULL="diskfull\n";

void m(){
  for(auto i=D.begin(); i!=D.end(); ){
    auto j=next(i);
    if(j!=D.end() && i->f && j->f){
      j->s=i->s; j->z+=i->z;
      i=D.erase(i);
    }else ++i;
  }
}

void w(const string& x,int need){
  int free_sum=0, dup=0;
  for(auto& b:D){ if(b.f) free_sum+=b.z; else if(b.n==x) dup=1; }
  if(dup){ cout<<ERR; return; }
  if(free_sum<need){ cout<<FULL; return; }

  for(auto i=D.begin(); i!=D.end(); ++i){
    if(i->f && i->z>=need){
      int st=i->s;
      D.insert(i, B{x,st,need,0});
      i->s+=need; i->z-=need;
      if(i->z==0) D.erase(i);
      m(); return;
    }
  }

  int r=need; auto i=D.begin();
  while(i!=D.end() && r>0){
    if(!i->f){ ++i; continue; }
    int u=min(i->z,r), st=i->s;
    D.insert(i, B{x,st,u,0});
    i->s+=u; i->z-=u; r-=u;
    if(i->z==0) i=D.erase(i); else ++i;
  }
  m();
}

void d(const string& x){
  int hit=0;
  for(auto& b:D) if(!b.f && b.n==x){ b.f=1; hit=1; }
  if(!hit){ cout<<ERR; return; }
  m();
}

void s(const string& x){ 
  int hit=0, first=1;
  for(auto& b:D) if(!b.f && b.n==x){
    if(!first) cout<<" ";
    cout<<b.s; first=0; hit=1;
  }
  if(!hit) cout<<ERR; else cout<<"\n";
}

void c(){
  int cur=0; list<B> N;
  for(auto& b:D) if(!b.f){
    if(!N.empty() && N.back().n==b.n && N.back().s+N.back().z==cur)
      N.back().z+=b.z;
    else
      N.push_back(B{b.n,cur,b.z,0});
    cur+=b.z;
  }
  if(cur<V) N.push_back(B{"",cur,V-cur,1});
  D.swap(N);
}

int main(){
  cin>>V;
  D.push_back(B{"",0,V,1});

  string cmd;
  while(cin>>cmd){
    char o=cmd[0];
    if(o=='e') break;
    if(o=='w'){ string x; int a; cin>>x>>a; w(x,a); }
    else if(o=='d'){ string x; cin>>x; d(x); }
    else if(o=='s'){ string x; cin>>x; s(x); }
    else if(o=='c'){ c(); }
  }
}
