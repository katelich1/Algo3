#include <iostream>
#include <string>
using namespace std;

int min_movimientos(const string& s, char l='a'){
    // caso base de 1 elemento, si ya es l-lindo no necesito mover, si no, es 1 movimiento
    if (s.length()==1 and s[0]==l){
        return 0;
    } else if (s.length()==1) {
        return 1;
    }
    //divide considerando n=2^k, o sea que es par
    int mitad = s.length()/2;
    // conquer
    string mitad_izq = s.substr(0,mitad);
    string mitad_der = s.substr(mitad);
    // combine
    // necesito que alguna mitad sea todo l, me fijo el costo de cada opción
    int costo_izq = 0;
    for (auto it = mitad_izq.begin(); it != mitad_izq.end(); it++) {
        if (*it!=l){
            costo_izq++;
        } 
    }
    int costo_der = 0;
    for (auto it = mitad_der.begin(); it != mitad_der.end(); it++) {
        if (*it!=l){
            costo_der++; 
        }
    }
    // ahora necesito que la mitad que no es toda l, sea l+1 lindo
    int opcion_izq_todal = costo_izq + min_movimientos(mitad_der,l+1);
    int opcion_der_todal = costo_der + min_movimientos(mitad_izq,l+1);
    // devuelvo la opcion con menor costo
    return min(opcion_izq_todal,opcion_der_todal);
}


int main() { 
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin>>t; 
    for(int i=0;i<t;i++){
        int n;
        string s;
        cin >> n;
        cin >> s;
        int res = min_movimientos(s);
        cout << res << "\n";
    }
return 0;
}
