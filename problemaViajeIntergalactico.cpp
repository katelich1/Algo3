#include <iostream> 
#include <tuple>
#include <bits/stdc++.h>
#include <vector>
#include <queue>
#include <algorithm> 
using namespace std; 

void agregarAristaNODirigidaPesada(vector<vector<tuple<long long, long long>>>& grafo, long long desde, long long hacia, long long peso) { //agrego aristas con peso
    grafo[desde].push_back(make_tuple(hacia,peso));
    grafo[hacia].push_back(make_tuple(desde,peso));
}

vector<vector<tuple<long long, long long>>> init(long long n){  //creo grafo a partir de nodos
    vector<vector<tuple<long long, long long>>> grafo(n); 
    return grafo;
}


long long dijkstra(vector<vector<tuple<long long, long long>>>& grafo, vector<vector<long long>>& tiemposDeEspera, long long inicio, long long fin) { //devuelve dsitancia min entre nodos n y m
    //la cola S guarda los vertices candidatos a mejorar los caminos de los nodos
    priority_queue<tuple<long long, long long>> S;   //uso cola de prioridad porque voy a querer tomar un valor minimo de la clave 
    //S.top().first = tiempo acumulado (clave)
    //S.top().second = nodo

    long long INF = 1e18; //distancia para nodos no alcanzables
    vector<long long> CM(grafo.size(),INF); //inicializo distancia en inf para cada nodo del grafo
    CM[inicio]=0; // distancia a si mismo es 0
    S.push(make_tuple(0,inicio)); 
    while (!S.empty()){ //mientras haya posibles mejoras
        tuple<long long,long long> actual = S.top(); //tomo el nodo con menor distancia conocida (gracias a la cola de prioridad)
        long long t_actual = -get<0>(actual);   // pongo en negativo para restaurar signo
        long long v_actual = get<1>(actual);
        S.pop(); //lo saco de S porque lo que suceda en las siguientes lineas define ya su distancia final
    
        if (t_actual>CM[v_actual]) continue; // si el camino nuevo es mas largo que el conocido, no me sirve

        //chequeo tiempos de espera
        long long indice = 0;
        bool HayQueEsperar = true;
        while (HayQueEsperar) {
            HayQueEsperar=false;
            //como estan en orden ascendente, avanzo hasta la primera espera que sea mayor o igual a mi t_actual, no me sirve chequear antes de eso
            while (indice<tiemposDeEspera[v_actual].size() and tiemposDeEspera[v_actual][indice]< t_actual){
                indice++;
            }

            if (indice < tiemposDeEspera[v_actual].size() && tiemposDeEspera[v_actual][indice] == t_actual) {
                t_actual++;
                indice++;
                HayQueEsperar = true;
            }
        }      

        //actualizo luego de las esperas
        if (t_actual<CM[v_actual]){
            CM[v_actual]=t_actual;
        }

        //continuo con dijkstra
        for (long long i=0;i<grafo[v_actual].size();i++) { //si no, visito vecinos del nodo actual para encontrar ese camino menor al conocido
            long long vecino = get<0>(grafo[v_actual][i]);
            long long peso = get<1>(grafo[v_actual][i]);
            long long tiempo_llegada = t_actual + peso;
            if (CM[vecino]>tiempo_llegada){ //si encuentro un camino mas corto al conocido
                CM[vecino]=tiempo_llegada; //me lo guardo
                S.push(make_tuple(-CM[vecino],vecino)); //agrego a la cola para luego evaluar los caminos nuevos que me de, en negativo para mantener el orden de prioridad
            }
        }
    } 
    //cuando salgo del while ya S esta vacia o sea no hay caminos que puedan mejorar las distancias encontradas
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
  agregarAristaNODirigidaPesada(G,planeta_a-1,planeta_b-1,peso_transf); //corrijo indices
}
vector<vector<long long>> tiemposDeEspera(n_nodos); //me guardo los tiempos de espera de cada nodo en la posicion del nodo correspondiente. Ejemplo con el 2do input quedaria: [[],[3],[]]
for (long long i=0;i<n_nodos;i++){
  long long cant_momentos;
  cin>> cant_momentos;
  for (long long j=0;j<cant_momentos;j++){
    long long tiempo_espera;
    cin >> tiempo_espera;
    tiemposDeEspera[i].push_back(tiempo_espera);
  }
}
long long INF = 1e18;
long long res =dijkstra(G,tiemposDeEspera,0,n_nodos-1);
if (res == INF){
    cout << -1<<"\n";
} else {
    cout<<res<<"\n";
}

return 0; 
}