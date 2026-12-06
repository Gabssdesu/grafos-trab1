#ifndef GRAFO_H
#define GRAFO_H

#include <vector>

using namespace std;

class Grafo {
private:
    int numVertices;
    vector<vector<int>> adj;

public:
    Grafo(int vertices);

    void adicionarAresta(int origem, int destino);
};

#endif
