#include <bits/stdc++.h>
using namespace std;

typedef vector<int> vec;

//Matriz para reconstruir la LIS (igual idea que en LCS)
typedef vector<vec> matS;

// dp[i] = longitud de la LIS que TERMINA en i
int LIS_aux(int i, vec& arr, vec& dp, matS& rec) {

    // Si ya lo calculé, lo reutilizo
    if(dp[i] != -1) return dp[i];

    // Caso base: al menos un elemento (el mismo)
    dp[i] = 1;

    //Inicializamos la subsecuencia con el mismo elemento
    rec[i].push_back(arr[i]);

    //Recorremos los numeros anteriores en busca de un numero menor, para ver la subsecuencia creciente
    for(int j = 0; j < i; j++) {
        if(arr[j] < arr[i]) {

            //cout << "Comparando arr[" << j << "] = " << arr[j] << " con arr[" << i << "] = " << arr[i] << "\n";
            
            //comparamos el valor actual dp[i] con lo que salga de la recursión, que es la longitud de la LIS que termina en j, más 1 por el elemento actual
            int candidato = 1 + LIS_aux(j, arr, dp, rec);

            if(candidato > dp[i]) {
                dp[i] = candidato;

                // Igual que en LCS: copiamos la mejor subsecuencia y agregamos el actual
                rec[i] = rec[j];
                rec[i].push_back(arr[i]);
            }
        }
    }

    return dp[i];
}

int LIS(vec& arr) {
    int n = arr.size();

    // Inicializamos el vector dp con -1 para indicar que aún no se han calculado las longitudes de las subsecuencias
    vec dp(n, -1);

    // Estructura para reconstrucción (igual que LCS pero 1D)
    matS rec(n);

    // Variable para almacenar la longitud máxima de la subsecuencia creciente encontrada
    //es decir contador 0
    int res = 0;

    //Para saber dónde termina la mejor LIS
    int mejorIndex = 0;

    //Recorremos cada elemento para calcular LIS que termina en ese elemento, y actualizamos el resultado máximo
    for(int i = 0; i < n; i++) {
        int val = LIS_aux(i, arr, dp, rec);

        if(val > res) {
            res = val;
            mejorIndex = i;
        }
    }

    //Imprimir la subsecuencia como en LCS
    cout << "Secuencia LIS: ";
    for(int x : rec[mejorIndex]) cout << x << " ";
    cout << "\n";

    return res;
}

int main() {

    vector<int> arr = {3, 2, 1, 20};

    cout << "LIS: " << LIS(arr) << endl;

    return 0;
}