#include "Solucao.h"

#include <stdexcept>


Solucao::Solucao(int n) {
    if (n <= 0) {
        throw invalid_argument("Numero de vertices invalido.");
    }

    numVertices = n;

    graus.resize(n, 0);
}

void Solucao::adicionarAresta(int u, int v) {

    if (u < 0 || v < 0 ||
        u >= numVertices || v >= numVertices) {
        throw out_of_range("Vertice invalido.");
    }

  
    if (u == v) {
        throw invalid_argument("Nao pode adicionar laco.");
    }

    arestas.push_back({u, v});

    
    graus[u]++;
    graus[v]++;
}


const vector<pair<int, int>>& Solucao::getArestas() const {
    return arestas;
}


int Solucao::getGrau(int v) const {

    if (v < 0 || v >= numVertices) {
        throw out_of_range("Vertice invalido.");
    }

    return graus[v];
}

int Solucao::contarFolhas() const {

    int folhas = 0;

    for (int i = 0; i < numVertices; i++) {
        if (graus[i] == 1) {
            folhas++;
        }
    }

    return folhas;
}


int Solucao::getNumVertices() const {
    return numVertices;
}