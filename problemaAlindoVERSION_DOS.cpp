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
// if (es_llindo("a", 'a') != true) 
//     cout << "Fallo en es_llindo(\"a\", 'a')" << endl;

// if (es_llindo("aa", 'a') != false) 
//     cout << "Fallo en es_llindo(\"aa\", 'a')" << endl;

// if (es_llindo("aaab", 'a') != false) 
//     cout << "Fallo en es_llindo(\"aaab\", 'a')" << endl;

// if (es_llindo("aacb", 'a') != true) 
//     cout << "Fallo en es_llindo(\"aacb\", 'a')" << endl;

if (min_movimientos("ccde", 'c') != 0) 
    cout << "Fallo en min_movimientos(\"ccde\", 'c')" << endl;

if (min_movimientos("xxyzwwww", 'w') != 0) 
    cout << "Fallo en min_movimientos(\"xxyzwwww\", 'w')" << endl;

if (min_movimientos("aaaadcbb") != 0) 
    cout << "Fallo en min_movimientos(\"aaaadcbb\", 'a')" << endl;

if (min_movimientos("bbaaceaa") != 4) 
    cout << "Fallo en min_movimientos(\"bbaaceaa\", 'a')" << endl;

if (min_movimientos("jkghasdf") != 7) 
    cout << "Fallo en min_movimientos(\"jkghasdf\", 'a')" << endl;

if (min_movimientos("x") != 1) 
    cout << "Fallo en min_movimientos(\"x\", 'a')" << endl;

if (min_movimientos("da") != 1) 
    cout << "Fallo en min_movimientos(\"da\", 'a')" << endl;

if (min_movimientos("ccddaabb") != 5) 
    cout << "Fallo en min_movimientos(\"ccddaabb\", 'a')" << endl;
cout << "ejecutado" << endl;
return 0;
}

// función que me cuenta la cantidad de elementos distintos a l en mi string s
// int cuantos_distintos(const string& s, char l){
//    int res = 0;
//     for (auto it = s.begin(); it != s.end(); it++) {
//         if (*it!=l){
//             res ++; 
//         }
//     } 
//     return res;
// }
// int costo_izq = cuantos_distintos(mitad_izq,l);
// int costo_der = cuantos_distintos(mitad_der,l);
    

// bool es_llindo(const string& s, char l) {
//     // caso base string de 1 solo char
//     if (s.length() == 1) {
//         return s[0]== l;
//     }
//     // caso longitud>1
//     //divide considerando n=2^k, o sea que es par
//     int mitad = s.length()/2;
//     //conquer
//     string mitad_izq = s.substr(0,mitad);
//     string mitad_der = s.substr(mitad);
//     // combine
//     // caso en que NO son todos iguales en la 1ra mitad
//     if (cuantos_distintos(mitad_izq,l)!=0) {
//         // me fijo si lo son en la 2da mitad
//         if (cuantos_distintos(mitad_der,l)==0){
//         // caso en que mitad derecha son todos l, me fijo que mitad izq sea l+1 lindo 
//             return es_llindo(mitad_izq,l+1);  
//         // caso en que ninguna mitad tiene todos l
//         } else {
//             return false;
//         }
//     // caso en que mitad izq es todo l, me fijo que mitad der sea l+1 lindo
//     } else {
//         return es_llindo(mitad_der,l+1);  
//     }
// }