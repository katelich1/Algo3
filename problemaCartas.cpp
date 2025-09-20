#include <iostream> 
#include <string> 
#include <vector>
#include <algorithm> 
using namespace std; 

//variables globales 
vector<int> cartas; // todas las cartas 
vector<bool> disponibles; // cartas disponibles para repartir
vector<int> favoritas; // favoritas[0]= la carta favorita del 1er jugador
vector<int> felicidades; // felicidades[0]=la felicidad de recibir 1 carta favorita

// correccion: No importa el orden de las cartas ni cuáles son, solo cuántas veces aparece cada número 𝑓𝑗 en el mazo
// Para cada valor favorito 𝑓, contar cuántos jugadores lo tienen (𝑚) y cuántas cartas con ese número hay (𝑐).
// se resuelve con DP de mochila

// un jugador puede recibir como maximo k favoritas (o sea, todas las cartas que recibe)
// dp[n][k] = maxima alegria acumulada repartiendo a n jugadores k cantidad de cartas  

int maxima_alegria(int n,int k){
    vector<vector<int>> dp(n,vector<int>(k));
    for (int i = 0; i < k; i++) dp[0][i] = 0; // caso base, 0 jugadores
    for (int i = 0; i < n; i++) dp[i][0] = 0; // caso base, 0 cartas
    for (int c=1;c<=k;c++){ //i es la cantidad de cartas, arranco desde subproblema de 1 carta hasta k cartas (asi o desde 0 a k-1)
        for (int j=1;j<=n;j++){ //pruebo las alegrias tomando desde 1 jugador hasta n (asi o desde 0 a n-1)
            //ESTO LO BORRO?: dp[l][r]=1+dp[l+1][r]; // primer caso candidato, borrar solo el primer elem de mi substring
            for (int f=0;f<=c;f++){ // pruebo darle desde 0 favoritas hasta i favoritas
                if (s[l]==s[k]){ // aca chequear que haya favoritas disponibles
                    dp[l][r]=min(dp[l][r],dp[l+1][k-1]+dp[k][r]); 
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
disponibles.resize(n*k)
for (i=0;i<n*k;i++){
  cin>>cartas[i];
  disponibles[i]=true; //al iniciar, todas estan disponibles
}
favoritas.resize(n);
for (i=0;i<n;i++){
  cin<<favoritas[i];
}
felicidades.resize(k);
for (i=0;i<k;i++){
  cin<<felicidades[i];
} 
cout<< maxima_alegria(n,k)<< "\n";
return 0; 
}
