#include "Grafo.h"

Grafo::Grafo(int vertices) {
    numVertices = vertices;
    adj.resize(vertices);
}

void Grafo::adicionarAresta(int origem, int destino) {
    adj[origem].push_back(destino);
    adj[destino].push_back(origem);
}

int Grafo::getNumVertices() const {
    return numVertices;
}

const vector<int>& Grafo::getVizinhos(int vertice) const {
    return adj[vertice];
}

int Grafo::getGrau(int vertice) const {
    return adj[vertice].size();
}