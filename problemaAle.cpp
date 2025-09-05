#include <iostream>
#include <cmath>
using namespace std;
//long long para n grandes, int no sirve
long long longitud_arbol (long long n) {
    if (n<=1) {
        return 1;
    }
    return 1 + 2*longitud_arbol(floor(n/2));
}
long long Ale_y_los_unos (long long n, long long l, long long r){
    //caso base 
    if (n==0 or l>r){
        return 0;
    }
    if (n==1){ 
        return 1; 
    } 
    long long longitud = longitud_arbol(n);
    long long medio = longitud/2; //iniciando en indice 0
    if (r<medio){ //el rango esta todo en el subarbol izq
        return Ale_y_los_unos(n/2, l, r);
    } else if (l>medio) {
        // todo el rango está a la derecha
        return Ale_y_los_unos(n/2, l-medio-1, r-medio-1); //reajusto indices al subarbol derecho
    } else {
        //el rango esta empieza en subarbol izq y termina en subarbol der, pero ambos son iguales porque hay simetria con respecto al centro del arbol
        long long izq= 0; //si caen justo en el medio, no lo sumo porque ya estoy sumando el medio después
        long long der= 0;
        if (l<medio) {
            izq = Ale_y_los_unos(n/2, l,medio-1); //cuento desde el indice izq al medio
        } 
        int centro = (n % 2); // sumo el valor del medio
        if (r>medio){
            der = Ale_y_los_unos(n/2,0,r-medio-1);
        }
        return izq + centro + der;
    }
}
int main() { 
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    long long n,l,r;
    cin >> n >> l>>r; 
    //ajusto indices basados en 0
    l--;r--;
    cout<< Ale_y_los_unos(n,l,r)<<"\n";    
    return 0;
}
