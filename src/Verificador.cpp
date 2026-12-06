
#include "Verificador.h"
#include <vector>
#include <utility>

using namespace std;

// Verifica se todas as arestas da solução existem no grafo original
bool Verificador::verificarArestas(
    const Grafo& grafo,
    const Solucao& solucao
) {
    const auto& arestas = solucao.getArestas();

    for (const auto& aresta : arestas) {
        int u = aresta.first;
        int v = aresta.second;

        if (u < 0 || v < 0 ||
            u >= grafo.getNumVertices() ||
            v >= grafo.getNumVertices()) {
            return false;
        }

        bool existe = false;

        for (int vizinho : grafo.getVizinhos(u)) {
            if (vizinho == v) {
                existe = true;
                break;
            }
        }

        if (!existe) {
            return false;
        }
    }

    return true;
}

// Verifica se a solução é conexa
bool Verificador::verificarConectividade(
    const Grafo& grafo,
    const Solucao& solucao
) {
    int n = grafo.getNumVertices();

    if (n == 0) return false;

    vector<vector<int>> adj(n);

    for (const auto& aresta : solucao.getArestas()) {
        int u = aresta.first;
        int v = aresta.second;

        if (u < 0 || v < 0 || u >= n || v >= n)
            return false;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<bool> visitado(n, false);
    vector<int> pilha;

    pilha.push_back(0);
    visitado[0] = true;

    while (!pilha.empty()) {
        int atual = pilha.back();
        pilha.pop_back();

        for (int vizinho : adj[atual]) {
            if (!visitado[vizinho]) {
                visitado[vizinho] = true;
                pilha.push_back(vizinho);
            }
        }
    }

    for (bool v : visitado) {
        if (!v) return false;
    }

    return true;
}

// Verifica se a solução não possui ciclos
bool Verificador::verificarCiclos(
    const Grafo& grafo,
    const Solucao& solucao
) {
    int n = grafo.getNumVertices();

    vector<vector<int>> adj(n);

    for (const auto& aresta : solucao.getArestas()) {
        int u = aresta.first;
        int v = aresta.second;

        if (u < 0 || v < 0 || u >= n || v >= n)
            return false;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<bool> visitado(n, false);

    for (int inicio = 0; inicio < n; inicio++) {
        if (visitado[inicio]) continue;

        vector<pair<int, int>> pilha;
        pilha.push_back({inicio, -1});
        visitado[inicio] = true;

        while (!pilha.empty()) {
            int atual = pilha.back().first;
            int pai = pilha.back().second;
            pilha.pop_back();

            for (int vizinho : adj[atual]) {
                if (!visitado[vizinho]) {
                    visitado[vizinho] = true;
                    pilha.push_back({vizinho, atual});
                }
                else if (vizinho != pai) {
                    return false;
                }
            }
        }
    }

    return true;
}

// Verifica se a solução é uma árvore geradora válida
// e se a quantidade de folhas está correta
bool Verificador::verificar(
    const Grafo& grafo,
    const Solucao& solucao,
    int valorReportado
) {
    int n = grafo.getNumVertices();

    if (n == 0) return false;

    if (solucao.getNumVertices() != n)
        return false;

    // Uma árvore geradora possui exatamente n - 1 arestas
    if ((int)solucao.getArestas().size() != n - 1)
        return false;

    // Verifica se todas as arestas pertencem ao grafo original
    if (!verificarArestas(grafo, solucao))
        return false;

    // Verifica se não existem ciclos
    if (!verificarCiclos(grafo, solucao))
        return false;

    // Verifica se todos os vértices estão conectados
    if (!verificarConectividade(grafo, solucao))
        return false;

    // Recalcula a quantidade de folhas
    int folhas = solucao.contarFolhas();

    if (folhas != valorReportado)
        return false;

    return true;
}