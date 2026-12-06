#include "Grafo.h"

Grafo::Grafo(int vertices) {
    numVertices = vertices;
    adj.resize(vertices);
}

void Grafo::adicionarAresta(int origem, int destino) {
    adj[origem].push_back(destino);
    adj[destino].push_back(origem);
}
