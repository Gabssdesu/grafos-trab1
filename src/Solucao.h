#ifndef SOLUCAO_H
#define SOLUCAO_H

#include <vector>
#include <utility>

using namespace std;

class Solucao {
private:
    int numVertices;

   
    vector<pair<int, int>> arestas;

    
    vector<int> graus;

public:
    
    Solucao(int n);

    
    void adicionarAresta(int u, int v);


    const vector<pair<int, int>>& getArestas() const;

   
    int getGrau(int v) const;

   
    int contarFolhas() const;

  
    int getNumVertices() const;
};

#endif