#include <iostream> 
#include <string> 
#include <vector>
#include <algorithm> 
using namespace std; 

//variables globales 
vector<int> cant_disponibles; // cant_disponibles[i]=cant de cartas disponibles con el valor i
vector<int> cant_jugadores ; // cant_jugadores[i]=cant. de jugadores con la carta favorita i
vector<int> felicidades; // felicidades[i]=la felicidad de recibir i cartas favoritas
vector<tuple<int,int,int>> datos; //datos tiene (carta fav, disponibles de esa carta, jugadores cuya fav es esa carta)


//dp[i][j]=maxima alegria hasta los primeros i jugadores con misma carta favorita, repartiendo j cartas favortitas
// al i-esimo jugador le puedo dar x cartas favoritas: con x entre 0 y min(j,k)
// entonces d[i][j]= entre todos los x posibles, el max(dp[i-1][j-x] + hx) //al resto de jugadores (i-1) le quedan j-x cartas disponibles, porque le di x cartas al jugador i, entonces sume la alegria de las x cartas favoritas

int maxima_alegria(int n,int k, const vector<int>& felicidades){
    int limite = felicidades.size()-1; //para no irme de rango cuando itero en las x cartas a repartir al jugador i
    vector<vector<int>> dp(n+1,vector<int>(k+1,0)); //inicializo en 0, pongo n+1 y k+1 porque tomo indices desde 0 a n y desde 0 a k
    for (int i=1;i<=n;i++){ //i es la cantidad de jugadores, arranco desde subproblema de 1 jugador hasta n jugadores 
        for (int j=0;j<=k;j++){ // j es la cant. total de cartas favs repartidas entre los i jugadores
            for (int x = 0; x <= min(j, limite); x++) { // x es la cant de cartas favs dentro de las j disponibles que le doy a mi jugador actual
            // busco la maxima alegria entre darle x cartas favs a mi jugador actual, considerando que me quedan j cartas y que cada jugador recibe como maximo k cartas
                dp[i][j] = max(dp[i][j], dp[i-1][j-x] + felicidades[x]); 
                //dp[i-1][j-x] representa la alegria maxima de haberle repartido a los i-1 jugadores del subproblema anterior una cantidad de j-x cartas favoritas
            }
        }
    }
    return dp[n][k]; //maxima alegria total posible del subproblema 
}


int main() { 
ios::sync_with_stdio(false); 
cin.tie(NULL); 
int n, k;
cin>> n >> k ;
cant_disponibles.resize(100001); //inicializo con el valor max que puede tener una carta, asi cada indice representa una carta
for (int i=0;i<n*k;i++){
    int carta;
    cin>>carta;
    cant_disponibles[carta]+=1;
}
cant_jugadores.resize(100001); //indices de 0 a 100000 (limites del input)
for (int i=0;i<n;i++){
    int fj;
    cin>>fj;
    cant_jugadores[fj]+=1;
}
felicidades.resize(k+1);
felicidades[0]=0;
for (int i=1;i<=k;i++){
    cin>>felicidades[i];
} 
for (int i=0;i<=100000;i++){
    if(cant_jugadores[i]>0){ //si hay jugadores que tenga esa carta como fav, me interesa
        datos.push_back({i,cant_disponibles[i],cant_jugadores[i]});
    }
}
int alegria_total =0;
// voy a iterar con un for para cada carta favorita de datos, resolver un subproblema de dp[cant_jugadores][cant_disponibles] y sumarlo a la respuesta total global, no me interesan las cartas que no son favoritas
// puedo repartir como maximo min(cant_disponibles, cant_jugadores*k) entre los repetido jugadores que tienen ese fav. Tomo min porque no puedo repartir mas cartas de las disponibles
for (auto &info : datos) {
    int cant_j = get<2>(info);
    int cant_dispo = get<1>(info);
    alegria_total+=maxima_alegria(cant_j,min(cant_dispo,cant_j *k),felicidades);
}
cout<< alegria_total << "\n";
return 0; 
}

