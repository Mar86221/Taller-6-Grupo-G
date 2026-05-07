#include <bits/stdc++.h>
using namespace std;

typedef vector<int> vec;
typedef vector<vec> mat;

typedef vector<vector<string>> matS;

int LCS_aux(int n1, int n2, vec S1, vec S2, mat& dp, matS& rec) {
    if(n1 == 0 || n2 == 0) return 0; // Caso base: si alguna de las vec es vacía, la LCS es 0
    if(dp[n1][n2] != -1) return dp[n1][n2];// Si ya hemos calculado la LCS para estas longitudes, devuelve el resultado almacenado

    //Compara si los ultimos caracteres son iguales
    //Si no son iguales, se va a comparar el resultado de la izquierda y el resultado de arriba, para quedarse con el mayor
    if(S1[n1-1] == S2[n2-1]) {
        dp [n1][n2] = 1 + LCS_aux(n1-1, n2-1, S1, S2, dp, rec);

        //rec agrega la letra que coincide a la matriz y calcula la LCS para el subproblema con -1 en ambas vec
        rec[n1][n2] = rec[n1-1][n2-1] + to_string( S1[n1-1] );  // 
    } else {

        // Caso contrario en el segundo arreglo se va a quedar igual y en el primero se le resta 1
        int izq    = LCS_aux(n1,   n2-1, S1, S2, dp, rec);

        // Guardar la LCS encontrada hasta el momento
        int arriba = LCS_aux(n1-1, n2,   S1, S2, dp, rec);

        // Se compara el resultado de la izquierda y el resultado de arriba, para quedarse con el mayor
        if(izq > arriba) {
            dp [n1][n2] = izq;

            //Guarda la LCS encontrada
            rec[n1][n2] = rec[n1][n2-1];
        } else {
            dp [n1][n2] = arriba;

            // Guardar la LCS encontrada hasta el momento, heredando de arriba
            rec[n1][n2] = rec[n1-1][n2];    
        }
    }

    return dp[n1][n2];
}

int LCS(int n1, int n2, vec S1, vec S2) {

    // Se crea una matriz de tamaño (n1+1) x (n2+1) para almacenar los resultados de los subproblemas, inicializada con -1 para indicar que aún no se han calculado
    mat  dp (n1+1, vec(n2+1, -1));

    //Se crea una matriz para almacenar las LCS encontradas hasta el momento, se inicializa con cadenas vacías
    matS rec(n1+1, vector<string>(n2+1, ""));

    //pasamos el tamaño de cada palabra y las palabras a comparar, además de la matriz para almacenar los resultados de los subproblemas (dp) y la matriz para almacenar las LCS encontradas(rec)
    int resultado = LCS_aux(n1, n2, S1, S2, dp, rec);

    cout << "LCS: " << rec[n1][n2] << "\n";
    return resultado;
}

int main() {

    //Problema
    vec S1 = {1, 3, 4, 1, 2, 9};
    vec S2 = {3, 4, 9, 1, 2};

    // Tiene que imprimir 4, porque la LCS es "3412"
    cout << "La longitud de la LCS es: " << LCS(S1.size(), S2.size(), S1, S2) << "\n";

    return 0;
}