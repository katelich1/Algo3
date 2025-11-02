#include <iostream> 
#include <bits/stdc++.h>
#include <vector>
#include <queue>
#include <algorithm> 
using namespace std; 

void agregarAristaDirigida(vector<vector<long long>>& grafo, long long desde, long long hacia) {
    grafo[desde].push_back(hacia);
}


vector<vector<long long>> init(long long n){ //implemento grafo con lista de adyacencia
    vector<vector<long long>> grafo(n); 
    return grafo;
}
bool pertenece(vector<long long>& v, long long j){
    for (long long i=0;i<v.size();i++){
        if (v[i]==j){
            return true;
        }
    }
    return false;
}

long long bfs(vector<vector<long long>>& grafo, long long n, long long m) { //dsitancia min entre nodos n y m
    queue<long long> cola; //uso una cola porque implemente con lista de adyacencia
    long long INF_NEG = -100; //distancia para nodos no alcanzables
    long long cant_nodos = grafo.size();
    vector<long long> distancias(cant_nodos,INF_NEG); //inicializo distancia en menos inf para cada nodo del grafo
    distancias[n]=0; // distancia a si mismo es 0
    cola.push(n); 
    while (!cola.empty()){
        long long v=cola.front();
        cola.pop(); //saco el nodo porque luego del for ya voy a haber visto a sus vecinos, no me interesa mas
        for (long long j=0;j<grafo[v].size();j++){ //para cada vecino del nodo actual
            long long vecino = grafo[v][j]; 
            if (distancias[vecino]==INF_NEG){ //me fijo si ya lo visite
                distancias[vecino]=distancias[v]+1; //si aun no, le asigno la distancia en base al nodo actual que si fue visitado
                cola.push(vecino); //agrego el vecino a la cola para ver luego a sus vecinos
            }
            if(vecino==m){ //si ya llegue a m corto el for
                return distancias[vecino];
            }
        }
    }
    return distancias[m]; 
}

int main() { 
ios::sync_with_stdio(false); 
cin.tie(NULL); 
long long n, m;
cin>> n >> m ;
if (n>=m){ //caso base, nunca me va a servir multiplicar si quiero descender
    cout<< n-m << "\n";
} else { //n<m
    vector<vector<long long>> G = init(2*m+1); //inicializo grafo, mi cota superior de nodos es 2m, no tendria sentido pasarme de ese numero
    for (long long i=1;i<2*m + 1;i++){ //agrego aristas validas 
        if (i-1>=1){
            agregarAristaDirigida(G,i,i-1);
        } 
        if (2*i< 2*m + 1){ 
            agregarAristaDirigida(G,i,i*2);
        }
    }
    cout<< bfs(G,n,m) << "\n"; //bfs me calcula la distancia en clics de n a m
}
return 0; 
}

