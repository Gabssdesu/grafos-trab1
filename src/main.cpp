
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <stdexcept>

#include "Grafo.h"
#include "Solucao.h"
#include "Guloso.h"
#include "GulosoRandomizado.h"

using namespace std;

Grafo lerInstancia(const string &caminho)
{
    ifstream arquivo(caminho);

    if (!arquivo.is_open())
    {
        throw runtime_error("Nao foi possivel abrir a instancia.");
    }

    int numVertices, numArestas;
    string identificador, cabecalho;

    // Le quantidade de vertices
    arquivo >> identificador >> numVertices;

    if (identificador != "V:")
    {
        throw runtime_error("Formato invalido: quantidade de vertices.");
    }

    // Le quantidade de arestas
    arquivo >> identificador >> numArestas;

    if (identificador != "E:")
    {
        throw runtime_error("Formato invalido: quantidade de arestas.");
    }

    if (numVertices <= 0 || numArestas < 0)
    {
        throw runtime_error("Valores invalidos na instancia.");
    }

    // Ignora o cabecalho Edge_Id Vi Vj
    string coluna1, coluna2, coluna3;
    arquivo >> coluna1 >> coluna2 >> coluna3;

    Grafo grafo(numVertices);

    // Le as arestas
    for (int i = 0; i < numArestas; i++)
    {
        string idAresta;
        int u, v;

        if (!(arquivo >> idAresta >> u >> v))
        {
            throw runtime_error("Erro ao ler as arestas da instancia.");
        }

        // Converte os vertices de 1-based para 0-based
        u--;
        v--;

        if (u < 0 || u >= numVertices ||
            v < 0 || v >= numVertices)
        {
            throw runtime_error("Vertice fora do intervalo permitido.");
        }

        grafo.adicionarAresta(u, v);
    }

    return grafo;
}


// Executa o algoritmo guloso
void executarGuloso(const Grafo &grafo)
{
    cout << "\n========== GULOSO ==========\n";

    Guloso guloso;

    Solucao solucao = guloso.executar(grafo);

    cout << "Quantidade de folhas: "
        << solucao.contarFolhas() << endl;
}


// Executa o algoritmo guloso randomizado
void executarGulosoRandomizado(
    const Grafo &grafo,
    double alpha,
    int iteracoes)
{
    cout << "\n========== GULOSO RANDOMIZADO ==========\n";

    cout << "Alpha: " << alpha << endl;
    cout << "Iteracoes internas: " << iteracoes << endl;

    const int NUM_EXECUCOES = 10;

    GulosoRandomizado gulosoRandomizado(42);

    vector<int> resultados;

    int melhorResultado = -1;
    double somaResultados = 0;

    for (int i = 0; i < NUM_EXECUCOES; i++)
    {
        Solucao solucao = gulosoRandomizado.executar(
            grafo,
            alpha,
            iteracoes
        );

        int folhas = solucao.contarFolhas();

        resultados.push_back(folhas);

        somaResultados += folhas;

        if (folhas > melhorResultado)
        {
            melhorResultado = folhas;
        }

        cout << "Execucao " << i + 1
            << ": " << folhas << " folhas" << endl;
    }

    double media = somaResultados / NUM_EXECUCOES;

    cout << "\n---------- RESULTADOS ----------\n";

    cout << "Melhor solucao: "
         << melhorResultado << " folhas" << endl;

    cout << fixed << setprecision(2);

    cout << "Media das execucoes: "
         << media << " folhas" << endl;
}


int main(int argc, char *argv[])
{
    try
    {
        string caminho;

        // Recebe o caminho da instancia
        if (argc >= 2)
        {
            caminho = argv[1];
        }
        else
        {
            cout << "Digite o caminho da instancia: ";
            cin >> caminho;
        }

        // Le a instancia
        Grafo grafo = lerInstancia(caminho);

        cout << "\n========== INSTANCIA ==========\n";

        cout << "Vertices: "
            << grafo.getNumVertices() << endl;

        // Recebe os parametros do randomizado
        double alpha;
        int iteracoes;

        cout << "\nDigite o valor de alpha (0 a 1): ";
        cin >> alpha;

        cout << "Digite o numero de iteracoes internas: ";
        cin >> iteracoes;

        if (alpha < 0 || alpha > 1 || iteracoes <= 0)
        {
            throw invalid_argument("Parametros invalidos.");
        }

        // Executa os algoritmos
        executarGuloso(grafo);

        executarGulosoRandomizado(
            grafo,
            alpha,
            iteracoes
        );

    }
    catch (const exception &e)
    {
        cerr << "\nErro: " << e.what() << endl;
        return 1;
    }

    return 0;
}
