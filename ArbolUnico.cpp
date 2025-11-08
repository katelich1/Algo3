#include <iostream> 
#include <tuple>
#include <bits/stdc++.h>
#include <vector>
#include <queue>
# include <map >
#include <algorithm> 
using namespace std; 

//DISJOIN SET
// Se requieren dos arrays: parent[] y size[]
// size[v] almacena el número de elementos en el conjunto representado por v.
std::vector<int> parent;
std::vector<int> size;
void make_set(int v) {
  parent[v] = v;
  size[v] = 1;
}
int find_set(int v) {
// 1. Compresión de Trayectoria
  if (v == parent[v])
    return v;
  return parent[v] = find_set(parent[v]);
}
void union_sets(int a, int b) {
  a = find_set(a);
  b = find_set(b);
  if (a != b) {
// 2. Unión por Tamaño: Adjuntar el árbol más pequeño al más grande
    if (size[a] < size[b]){
      std::swap(a, b); // Asegura que 'a' es el representante del conjunto más grande
      parent[b] = a; // El conjunto más pequeño (b) se une a 'a'
      size[a] += size[b]; // Se actualiza el tamaño del nuevo conjunto (a)
    }  
  }  
}



//vector<vector<tuple<long long, long long>>> init(long long n){  //creo grafo a partir de nodos
//    vector<vector<tuple<long long, long long>>> grafo(n); 
//    return grafo;
//}

// .pop_back (); elimina el ultimo de la lista
// .pop_front();
//kruskal devuelve la tupla (mapa de aristas,K)
tuple<map<long long,tuple<long long, long long>>, long long> kruskal (map<long long,tuple<long long, long long>>& aristas){
  int i=0;
  while (i<grafo.size()) {
    
    
  }
}


int main() { 
ios::sync_with_stdio(false); 
cin.tie(NULL); 
long long n, m;
cin>> n >> m ;
  
//no me va a interesar mucho el grafo en si como lista enlazada, sino poder ver y trabajar en las aristas, los nodos serán los mismos
//vector<vector<tuple<long long, long long>>> G = init(n); //inicializo grafo 


 // {peso1: (nodo1,nodo2) , peso2: (nodo1,nodo3), ... } con peso1<=peso2<=... 
map<long long,tuple<long long, long long>> aristas;
for (long long i=0; i<m ; i++) { //agrego cada arista
  long long nodo1;
  long long nodo2;
  long long peso;
  cin>> nodo1 >> nodo2 >> peso ;
  map.insert(peso,make_tuple(nodo1,nodo2));
}
  
long long res = ;
cout >>res;
return 0; 
}
