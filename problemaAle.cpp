#include <iostream>
#include <cmath>
using namespace std;

double log_base(double x, double b) {
    return log(x) / log(b);
}

int Ale_y_los_unos (int n, int l, int r){
    //caso base 
    if (n==0){
        return 0;
    }
    if (n==1){ 
        if (l <= 1 and r >= 1) {
            return 1; // el único elemento está dentro del rango
        } else {
            return 0;  
        }                 // el rango no incluye este único elemento
    } 
    int longitud_arreglo_final = pow(2,(floor(log_base(n,2))+1)) - 1;
    int medio = floor(longitud_arreglo_final/2)+1;
    if (r<medio){
        return Ale_y_los_unos(n/2, l, r);
    } else if (l>medio) {
        // todo el rango está a la derecha
        return Ale_y_los_unos(n/2, l-medio, r-medio); //no entiendo esta parte
    } else {
        int izq = Ale_y_los_unos(n/2, l, medio-1);
        int centro = (n % 2); // porque el medio siempre es un único valor
        int der = Ale_y_los_unos(n/2, 1, r-medio);
        return izq + centro + der;
    }
}

int main() { 
    cout<< Ale_y_los_unos(6,3,6)<<endl;//3
    cout<< Ale_y_los_unos(9,4,11)<<endl;//5

return 0;
}