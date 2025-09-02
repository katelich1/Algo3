#include <iostream>
#include <string>
#include <stack>
using namespace std;
string transformacion_aux(int x, int y,  int cont,stack<int>& fila, string& res); 
string transformacion(int x, int y) {
    // primero chequeo que haya convertibilidad
    if ((y % 2 != 0 and y % 10 != 1) or (y<x)){
        return "NO";
    }
    // creo la fila y string propio del input para usarlos como parámetros en la función auxiliar
    stack<int> fila;
    string res;
    return transformacion_aux(x, y, 1, fila, res);
}
string transformacion_aux(int x, int y,  int cont,stack<int>& fila, string& res) {
    fila.push(y);
    if (y==x){
        while (not fila.empty()){
            res += to_string(fila.top()) + " ";
            fila.pop();
        }
        return "YES\n" + to_string(cont) + "\n" + res;
    } 
    if (y%2==0){
        y=y/2;
    } else {
        y=(y-1)/10;
    }
    return transformacion_aux(x,y,cont+1,fila,res);
}

int main() { 
    cout << transformacion(1,82) << endl; // YES, 5, 1 2 4 41 82
    cout << transformacion(2,45) << endl;
    cout << transformacion(3,12221) << endl;
    cout << transformacion(4,3) << endl;
return 0;
}