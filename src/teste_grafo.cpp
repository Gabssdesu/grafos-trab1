
#include <iostream>
#include "Grafo.h"

using namespace std;

int main() {

    Grafo g(5);

    g.adicionarAresta(0, 1);
    g.adicionarAresta(0, 2);
    g.adicionarAresta(1, 3);
    g.adicionarAresta(1, 4);

    cout << "Quantidade de vertices: "
        << g.getNumVertices() << endl;

    for (int i = 0; i < g.getNumVertices(); i++) {

        cout << "Vertice " << i << ": ";

        for (int vizinho : g.getVizinhos(i)) {
            cout << vizinho << " ";
        }

        cout << endl;

        cout << "Grau: " << g.getGrau(i) << endl;
    }

    return 0;
}
