#include <iostream> 
#include <tuple>
#include <bits/stdc++.h>
#include <vector>
#include <queue>
#include <map>
#include <set>
#include <algorithm> 
using namespace std; 

//DISJOIN SET
// Se requieren dos arrays: parent[] y sz[]
// sz[v] almacena el número de elementos en el conjunto representado por v.
std::vector<long long> parent;
std::vector<long long> sz;
void make_set(long long v) {
  parent[v] = v;
  sz[v] = 1;
}
long long find_set(long long v) {
// 1. Compresión de Trayectoria
  if (v == parent[v])
    return v;
  return parent[v] = find_set(parent[v]);
}
void union_sets(long long a, long long b) {
  a = find_set(a);
  b = find_set(b);
  if (a != b) {
// 2. Unión por Tamaño: Adjuntar el árbol más pequeño al más grande
    if (sz[a] < sz[b]){std::swap(a, b);}; // Asegura que 'a' es el representante del conjunto más grande
    parent[b] = a; // El conjunto más pequeño (b) se une a 'a'
    sz[a] += sz[b]; // Se actualiza el tamaño del nuevo conjunto (a)  
  }  
}


//kruskal devuelve la tupla (set de aristas,K)
tuple<set<tuple<long long, long long>>, long long> kruskal (long long n, map<long long,vector<tuple<long long, long long>>>& aristas){
  parent.resize(n);
  sz.resize(n);
  long long k=0;
  for (long long i=0;i<n;i++){
  make_set(i);
  }
  
  set<tuple<long long, long long>> aristas_AGM;

  for ( auto it = aristas.begin (); it != aristas.end (); ++it ) {
    long long peso = it->first;
    for (auto& arista : it->second) {
      long long nodo1 = get<0>(arista);
      long long nodo2 = get<1>(arista);
      if (find_set(nodo1)!=find_set(nodo2)){ //sigo pseudocodigo del cormen
        aristas_AGM.insert(arista);
        k+=peso;
        union_sets(nodo1,nodo2);
      }
    }
  }
  return make_tuple(aristas_AGM,k);
}


int main() { 
ios::sync_with_stdio(false); 
cin.tie(NULL); 
long long n, m;
cin>> n >> m ;
  
//no me va a interesar mucho el grafo en si como lista enlazada, sino poder ver y trabajar en las aristas, los nodos serán los mismos

 // {peso1: [(nodo1,nodo2),(nodo4,noo7)] , peso2: [(nodo1,nodo3)], ... } con peso1<=peso2<=... 
map<long long,vector<tuple<long long, long long>>> aristas;
for (long long i=0; i<m ; i++) { //agrego cada arista
  long long nodo1;
  long long nodo2;
  long long peso;
  cin>> nodo1 >> nodo2 >> peso ;
  aristas[peso].push_back(make_tuple(nodo1-1,nodo2-1)); //indexacion desde 0
}
tuple<set<tuple<long long, long long>>, long long> AGM = kruskal(n,aristas); //armo el agm normalmente con kruskal
set<tuple<long long, long long>> aristas_AGM = get<0>(AGM);
long long k=get<1>(AGM);


//reseteo el dsu para comparar las aristas con las del agm en las iteraciones del armado
  parent.resize(n);
  sz.resize(n);
  for (long long i=0;i<n;i++){
  make_set(i);
  }

long long res=0;
for ( auto it = aristas.begin (); it != aristas.end (); ++it ) { //recorro las aristas del grafo por peso ascendente
    long long peso = it->first;
    long long aristas_problematicas = 0;
    for (auto& arista : it->second) {
      long long nodo1 = get<0>(arista);
      long long nodo2 = get<1>(arista);
      if (aristas_AGM.count(arista)==0 and find_set(nodo1)!=find_set(nodo2)){ //si la arista no pertenece al AGM y conecta 2 componentes distintas --> podria haber armado el agm con esta arista
        aristas_problematicas+=1; //la idea seria sumar +1 a su peso, pero directamente lo cuento como una operacion mas
      }
    }
    for (auto& arista: it->second) {
      long long nodo1 = get<0>(arista);
      long long nodo2 = get<1>(arista);
      if(aristas_AGM.count(arista)!=0){ union_sets(nodo1,nodo2);} //una vez que ya recorri todas las problematicas de un mismo peso, hago la union del dsu que haria el agm antes de avanzar a recorrer el siguiente peso
    }
    res+=aristas_problematicas; //acumulo las operacions de aristas segun cada peso
    }
cout << res;
return 0; 
}
long long res = get<2>(kruskal(n, aristas,0));
cout << res;
return 0; 
}
