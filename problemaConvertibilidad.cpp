#include <iostream>
#include <string>
#include <stack>
using namespace std;

bool es_transformable(int x, int y){ 
    // caso base, son iguales o 'x' ya superó a 'y'
    if (x==y) { 
        return true; 
    } else if (x>y){ 
        return false; 
    } 
    // caso x<y
    // recursión con ambos caminos posibles
    return es_transformable(2*x,y) or es_transformable(10*x+1,y); 
}

// declaración de función auxiliar, recibe la fila y string propio de cada input
string transformacion_aux(int x, int y, int cont, stack<int>& fila, string& res);

// para cada input me creo una fila y un string que me armarán la cadena
string transformacion(int x, int y) {
    // primero chequeo que haya convertibilidad
    if (not es_transformable(x,y)){
        return "NO";
    }
    // creo la fila y string propio del input para usarlos como parámetros en la función auxiliar
    stack<int> fila;
    string res;
    return transformacion_aux(x, y, 1, fila, res);
}

string transformacion_aux(int x, int y, int cont,stack<int>& fila, string& res){
    // como estoy en el caso convertible, ya sé que 'y' va a pertenecer al output
    fila.push(y);
    // caso base, llegué a igualarlos
    if (x==y) {
        // paso los elementos de la fila al string para el output, resultando en el orden deseado (menor a mayor) por haber usado una fila
        while (not fila.empty()){
            res += to_string(fila.top()) + " ";
            fila.pop();
        }
        return "YES\n" + to_string(cont) + "\n" + res;
    } 
    // caso recursivo
    // si 'y' es par, es el doble del anterior 'x'
    if (y % 2 == 0) {
        y = y/2;
    } else {
    // si no, viene del (10x+1)
        y = (y-1)/10;
    } 
    // recursión 
    return transformacion_aux(x,y,cont+1,fila,res);
}

int main() { 
    cout << es_transformable(1,82) << endl;
    cout << es_transformable(2,45) << endl;
    cout << transformacion(1,82) << endl;
    cout << transformacion(2,45) << endl;
    cout << transformacion(3,12221) << endl;
    cout << transformacion(4,3) << endl;
return 0;
}