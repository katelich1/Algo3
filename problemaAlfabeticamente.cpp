#include <iostream> 
#include <string> 
#include <vector>
#include <algorithm> 
using namespace std; 

//constante para valores muy grandes, simula infinito 
const long long INF = 1e18; 

//variables globales 
vector<long long> costos; 
vector<string> palabras; 
vector<string> palabras_invertidas;
// estado 0 es normal
// estado 1 es invertido

//funcion auxiliar
string invertir(const string &s) {
    string palabra = s;
    reverse(palabra.begin(), palabra.end());
    return palabra;
}

//lógica top down
long long minimo_costo(int i_actual,int estado, vector<vector<long long>>&memo){ 
  long long &res = memo[i_actual][estado]; //representa el costo de ordenar hasta la palabra i_actual, que se encuentra en estado "estado" (normal o invertida)
  // si ya lo calculé, devuelvo el dato guardado
  if (res!=-1){ 
    return res; 
  } 
  // sino, inicializo en INF
  res = INF;
  // caso base, llegué a la primera palabra
  if (i_actual==0){
    if (estado==0) {
      res = 0;
    } else {
      res=costos[0];
    }
  } else {   // casos recursivos
     // defino mi palabra según el estado
     string palabra_actual="";
     if (estado==0){
      palabra_actual=palabras[i_actual];
    } else {
      palabra_actual=palabras_invertidas[i_actual];
    }
    for (int estado_prev = 0; estado_prev <= 1; estado_prev++) { // desconozco el estado de la palabra anterior, asi que pruebo ambas posibilidades
        string palabra_previa = "";
        if (estado_prev==0) {
          palabra_previa = palabras[i_actual-1];
        } else {
          palabra_previa = palabras_invertidas[i_actual-1];
        }
        if (palabra_previa <= palabra_actual) {
            long long subres = minimo_costo(i_actual-1, estado_prev, memo); // veo el costo acumulado hasta el punto anterior, evitando seguir si este era infinito
            if (subres < INF) {
                  // evito overflow al sumar costo a un infinito
              if (estado==0) {
                res = min(res, subres);
              } else {
                res = min(res,subres + costos[i_actual]);
              }
            }
        }
    }
  }
  return res;
}


int main() { 
ios::sync_with_stdio(false); 
cin.tie(NULL); 
int n;
cin>>n; 
costos.resize(n);
palabras.resize(n);
palabras_invertidas.resize(n);
for ( int i=0;i<n;i++) { 
  cin >> costos[i]; 
} 
for (int i = 0; i < n; i++) {
  cin >> palabras[i]; 
} 
for (int i=0; i<n;i++){
  palabras_invertidas[i]=invertir(palabras[i]);
}
vector<vector<long long>> memo(n,vector<long long>(2,-1)); 
long long opc1 =minimo_costo(n-1,0,memo); 
long long opc2= minimo_costo(n-1,1,memo); 
long long res=min(opc1,opc2); 
if (res>= INF){ 
  cout << -1 <<"\n"; 
} else { 
  cout << res << "\n"; 
} 
  return 0; 
}
