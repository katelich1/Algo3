#include <iostream>
#include <string>
#include <vector>
using namespace std;
bool transformacion_aux(int x, int y,vector<int>& v); 
vector<int> transformacion(int x, int y) {
    vector<int> v;
    if (transformacion_aux(x,y,v)){
        return v;
    } else {
        return {};
    }
}
bool transformacion_aux(int x, int y,vector<int>& v) {
    v.push_back(y);
    if (y==x){
        return true;
    }
    if (y<x){
    return false;
    } 
    if (y%2==0){
        y=y/2;
    } else if (y%10==1) {
        y=(y-1)/10;
    } else{
        return false;
    }
    return transformacion_aux(x,y,v);
}

int main() { 
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int x,y;
    cin >> x >> y; 
    vector<int> s=transformacion(x,y);
    if (s.empty()){
        cout<<"NO\n";
    } else{
        cout<<"YES\n"<<s.size()<<"\n";
        for(int i=s.size()-1;i>=0;i--){
            cout<<s[i]<<" "; 
        }
        cout << "\n";
    }
    return 0;
}
