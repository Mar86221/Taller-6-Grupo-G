#include <bits/stdc++.h>
using namespace std;

typedef vector<int> vec;
typedef vector<vec> mat;
typedef vector<vector<vector<int>>> matS;

int LCS_LIS_aux(int n1, int n2, vec& S1, vec& S2, mat& dp, matS& rec) {

    if(n1 == 0 || n2 == 0) return 0;

    if(dp[n1][n2] != -1) return dp[n1][n2];

    // Si coinciden
    if(S1[n1-1] == S2[n2-1]) {

        //valor es el numero que coincide en ambas secuencias
        int val = S1[n1-1];

        //Verificando que sea mayor que el último valor
        if(rec[n1-1][n2-1].empty() || val > rec[n1-1][n2-1].back()) {

            dp[n1][n2] = 1 + LCS_LIS_aux(n1-1, n2-1, S1, S2, dp, rec);

            //Guardamos la subsecuencia encontrada hasta el momento
            rec[n1][n2] = rec[n1-1][n2-1];
            rec[n1][n2].push_back(val);

            //guardamos el resultado y la subsecuencia encontrada, y retornamos
            return dp[n1][n2];
        }
    }

    //Comparando el resultado de la izquierda y el resultado de arriba, para quedarse con el mayor
    int izq    = LCS_LIS_aux(n1,   n2-1, S1, S2, dp, rec);
    int arriba = LCS_LIS_aux(n1-1, n2,   S1, S2, dp, rec);

    if(izq > arriba) {
        dp[n1][n2] = izq;
        rec[n1][n2] = rec[n1][n2-1];
    } else {
        dp[n1][n2] = arriba;
        rec[n1][n2] = rec[n1-1][n2];
    }

    return dp[n1][n2];
}

int LCS_LIS(vec& S1, vec& S2) {

    int n1 = S1.size();
    int n2 = S2.size();

    //Creando la matriz dp y rec para memoización y reconstrucción
    mat dp(n1+1, vec(n2+1, -1));
    matS rec(n1+1, vector<vector<int>>(n2+1));

    int res = LCS_LIS_aux(n1, n2, S1, S2, dp, rec);

    //cout << "Secuencia LCS + LIS: ";
    for(int x : rec[n1][n2]) cout << x << " ";
    cout << "\n";

    return res;
}

int main() {

    vector<int> S1 = {3, 10, 2, 1, 20};
    vector<int> S2 = {3, 2, 1, 20, 10};

    cout  << LCS_LIS(S1, S2) << "\n";

    return 0;
}