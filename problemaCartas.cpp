#include <iostream> 
#include <string> 
#include <vector>
#include <algorithm> 
using namespace std; 

int maxima_alegria(int n,int k){
    vector<vector<int>> dp(n,vector<int>(n));
    for (int i = 0; i < n; i++) dp[i][i] = 1; // caso base, string de longitud 1
    for (int i=2;i<=n;i++){ //i es la longitud del substring, arranco desde subproblema de longitud 2 hasta la longitud n
        for (int l=0;l<=n-i;l++){ //pruebo los costos tomando substrings s(l...r) cambiando los indices l,r
            int r=l+i-1; //el r lo calculo a partir del l para mantener bien el rango
            dp[l][r]=1+dp[l+1][r]; // primer caso candidato, borrar solo el primer elem de mi substring
            for (int k=l+1;k<=r;k++){
                if (s[l]==s[k]){ 
                    dp[l][r]=min(dp[l][r],dp[l+1][k-1]+dp[k][r]); 
                    //el minimo entre el 1er candidato y el nuevo candidato: borrar el bloque medio de cada substring cuyos extremos son iguales luego y fusionar extremos)
                }
            }
        }
    }
    return dp[0][n-1];   
}


int main() { 
ios::sync_with_stdio(false); 
cin.tie(NULL); 
int n, k;
cin>>n, k; //chequear la coma
vector<int> cartas(n*k); //asi ajusto la dimension?
for (i=0;i<n*k;i++){
  cin>>carta;
  cartas.append(carta); //algo asi?
}
vector<int> favoritas(n);
for (i=0;i<n;i++){
  cin<<f;
  favoritas.append(f);
}
vector<int> felicidades(k);
for (i=0;i<k;i++){
  cin<<h;
  felicidades.append(h);
} 
cout<< maxima_alegria(n,k)<< "\n";
return 0; 
}
