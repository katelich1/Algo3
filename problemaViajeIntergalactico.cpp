#include <iostream> 
#include <tuple>
#include <bits/stdc++.h>
#include <vector>
#include <queue>
#include <algorithm> 
using namespace std; 

// en realidad tengo que guardar el tiempo que va pasando en peso! no solo el peso de la arista si no el tiempo transcurrido, porque a medida que avanzo pasa el tiempo y quiero poder compararlo con los tiempos de espera
// PENDIENTE RESOLVER ESO, pero primero arranco a armar dijkstra
//armo un nodo por cada tiempo como el ej. en clase? es muy caro, como voy actualizando el tiempo? me guardo el peso de las aristas o es al pedo?


//COMPLETAR O ARMAR FUNCION ACTUALIZAR TIEMPO A PARTE
void agregarAristaDirigidaPesada(vector<tuple<vector<tuple<long long, long long>>,long long>>& grafo, long long desde, long long hacia, long long peso) {
    grafo[desde].push_back((hacia,peso));
}
vector<tuple<vector<tuple<long long, long long>>,long long>> init(long long n, long long t_acc){ //guardo el tiempo acumulado hasta el nodo actual
    vector<vector<tuple<long long, long long>>> grafo(n); 
    for (long long i = 0; i < n; ++i) {
        get<1>(grafo[i]) = 0;  // inicializo en 0
    }
    return grafo;
}

//COMPLETAR
long long dijkstra(vector<vector<tuple<long long, long long>>>& grafo, long long inicio, long long fin) { //dsitancia min entre nodos n y m
    //ALGO ACA VER QUE <long long> S; //uso una cola porque implemente con lista de adyacencia ////creo una cola de prioridad??
    long long INF = 1e18; //distancia para nodos no alcanzables
    long long cant_nodos = grafo.size();
    vector<long long> CM(cant_nodos,INF_NEG); //inicializo distancia en menos inf para cada nodo del grafo
    CM[inicio]=0; // distancia a si mismo es 0
    for (int i=1;i<cant_nodos;i++){ //el primer for del pseudocodigo
      if ( //si nodo i pertenece a vecinos de inicio//ACA USO DISJOIN SET PARA VER SI EXISTE LA ARISTA? ) {
          CM[i]=longitud(inicio,i); //esta longitud la calculo con bfs??
        } else {
          CM[i]=INF;
        }
    }
    while ( //S != V, chequear como hacer esto y agarrar un w // and CM[w]<INF) { 
        //elegir...
        //S = ...
        for (....) {
          if (CM[inicio]>CM[w] + longitud(w,inicio)){
            CM[inicio]=CM[w] + longitud(w,inicio);
          }
        }
      } 
    return CM[fin]; 
}
 
int main() { 
ios::sync_with_stdio(false); 
cin.tie(NULL); 
long long n_nodos, m_aristas;
cin>> n_nodos >> m_aristas ;
vector<vector<tuple<long long, long long>>> G = init(n_nodos); //inicializo grafo 
for (long long i=0; i<m_aristas ; i++) { //agrego cada arista
  long long planeta_a;
  long long planeta_b;
  long long peso_transf;
  cin>> planeta_a >> planeta_b >> peso_transf ;
  agregarAristaDirigidaPesada(G,planeta_a,planeta_b,peso_transf); 
}
vector<vector<long long>> tiemposDeEspera(n_nodos); //me guardo los tiempos de espera de cada nodo en la posición del nodo correspondiente. Ejemplo con el 2do input quedaria: [[],[3],[]]
for (long long i=0;i<n_nodos;i++){
  long long cant_momentos;
  cin>> cant_momentos >> ;
  for (long long j=0;j<cant_momentos;j++){
    long long tiempo_espera;
    cin >> tiempo_espera >>;
    tiemposDeEspera[i].push_back(tiempo_espera);
  }
}

cout<< dijkstra(G,1,n) << "\n"; 

return 0; 
}
