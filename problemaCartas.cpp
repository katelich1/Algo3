#include <iostream> 
#include <string> 
#include <vector>
#include <algorithm> 
using namespace std; 

//variables globales 
vector<int> cartas; // todas las cartas 
vector<int> favoritas; // favoritas[0]= la carta favorita del 1er jugador
vector<int> felicidades; // felicidades[0]=la felicidad de recibir 1 carta favorita

//dp[i][j]=maxima alegria hasta los primeros i jugadores con misma carta favorita, repartiendo j cartas favortitas
// al i-esimo jugador le puedo dar x cartas favoritas: con x entre 0 y min(j,k) 
// entonces d[i][j]= entre todos los x posibles, el max(dp[i-1][j-x] + hx) //al resto de jugadores (i-1) le quedan j-x cartas disponibles, porque le di x cartas al jugador i, entonces sume la alegria de las x cartas favoritas


// correccion: No importa el orden de las cartas ni cuáles son, solo cuántas veces aparece cada número 𝑓𝑗 en el mazo (por eso la pista de los profes)
// Para cada valor favorito 𝑓, contar cuántos jugadores lo tienen (repetido) y cuántas cartas con ese número hay (disponibles).
// se resuelve agrupando por numero fav
// voy a iterar con un for para cada carta favorita, resolver un subproblema de dp[repetido][disponibles] y sumarlo a la respuesta total global, no me interesan las cartas que no son favoritas
// la iteracion y acumulacion de alegria la hago en MAIN

para cada numero en favoritos:
    repetido = apariciones(numero, favoritos) //cuantos jugadores tienen ese numero como favorito
    disponibles = apariciones(numero, cartas)
puedo repartiro como maximo min(cartas_disponibles, repetido*k) entre los repetido jugadores que tienen ese fav. Tomo min porque no puedo repartir mas cartas de las disponibles


int maxima_alegria(int n,int k){
    vector<vector<int>> dp(n,vector<int>(k));
    dp[0][0]=0;
    for (int c=1;c<=k;c++){ //i es la cantidad de cartas, arranco desde subproblema de 1 carta hasta k cartas (asi o desde 0 a k-1)
        for (int j=1;j<=n;j++){ //pruebo las alegrias tomando desde 1 jugador hasta n (asi o desde 0 a n-1)
            //ESTO LO BORRO?: dp[l][r]=1+dp[l+1][r]; // primer caso candidato, borrar solo el primer elem de mi substring
            for (int f=0;f<=c;f++){ // pruebo darle desde 0 favoritas hasta i favoritas
                if (s[l]==s[k]){ // aca chequear que haya favoritas disponibles
                    dp[n][r]=max(dp[l][r],dp[l+1][k-1]+dp[k][r]); //cambiar esto
                }
            }
        }
    }
    return dp[n][k];   //devolver la maxima alegria con el input, n jugadores y k cartas
}


int main() { 
ios::sync_with_stdio(false); 
cin.tie(NULL); 
int n, k;
cin>> n >> k ; //chequear la coma
cartas.resize(n*k); 
for (i=0;i<n*k;i++){
  cin>>cartas[i];
}
favoritas.resize(n);
for (i=0;i<n;i++){
  cin<<favoritas[i];
}
felicidades.resize(k+1);
felicidades[0]=0;
for (i=1;i<=k;i++){
  cin<<felicidades[i];
} 
long long alegria_total =0;
cout<< maxima_alegria(n,k)<< "\n";
return 0; 
}
