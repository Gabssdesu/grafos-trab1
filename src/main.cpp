#include <chrono>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Grafo.h"
#include "Guloso.h"
#include "GulosoRandomizado.h"
#include "GulosoRandomizadoReativo.h"
#include "Leitor.h"
#include "SaidaSolucao.h"
#include "Solucao.h"
#include "Verificador.h"

using namespace std;

// Parametros lidos da linha de comando
struct Parametros
{
    string instancia;
    string algoritmo;

    double alfa = 0.1;
    vector<double> alfas = {0.05, 0.10, 0.15, 0.20, 0.30, 0.40, 0.50};
    int iteracoes = -1; // -1 = usar o padrao do algoritmo
    int bloco = 30;

    bool sementeInformada = false;
    unsigned int semente = 0;

    string csv = "resultados.csv";
    string saida;
    bool imprimirArestas = false;
};

static void imprimirUso(const char *programa)
{
    cout << "Uso:\n"
         << "  " << programa << " <instancia> guloso      [opcoes]\n"
         << "  " << programa << " <instancia> randomizado [--alfa A] [--iteracoes N] [opcoes]\n"
         << "  " << programa << " <instancia> reativo     [--alfas a1,a2,...] [--iteracoes N] [--bloco B] [opcoes]\n"
         << "\nPadroes: randomizado alfa=0.1 e 30 iteracoes;\n"
         << "         reativo alfas=0.05,0.1,0.15,0.2,0.3,0.4,0.5, 300 iteracoes e bloco=30.\n"
         << "\nOpcoes:\n"
         << "  --semente S   semente de randomizacao (padrao: gerada pela data/hora)\n"
         << "  --csv ARQ     arquivo CSV de resultados (padrao: resultados.csv)\n"
         << "  --saida ARQ   salva a arvore em ARQ (formato do csacademy graph editor)\n"
         << "  --arestas     imprime as arestas da arvore na tela\n";
}

static vector<double> lerListaAlfas(const string &texto)
{
    vector<double> alfas;
    stringstream ss(texto);
    string item;

    while (getline(ss, item, ','))
    {
        alfas.push_back(stod(item));
    }

    return alfas;
}

static Parametros lerParametros(int argc, char *argv[])
{
    if (argc < 3)
    {
        throw invalid_argument("Informe a instancia e o algoritmo.");
    }

    Parametros p;
    p.instancia = argv[1];
    p.algoritmo = argv[2];

    if (p.algoritmo != "guloso" && p.algoritmo != "randomizado" && p.algoritmo != "reativo")
    {
        throw invalid_argument("Algoritmo desconhecido: " + p.algoritmo);
    }

    for (int i = 3; i < argc; i++)
    {
        string opcao = argv[i];

        auto valor = [&]() -> string
        {
            if (i + 1 >= argc)
            {
                throw invalid_argument("Falta o valor de " + opcao);
            }
            return argv[++i];
        };

        if (opcao == "--alfa")
            p.alfa = stod(valor());
        else if (opcao == "--alfas")
            p.alfas = lerListaAlfas(valor());
        else if (opcao == "--iteracoes")
            p.iteracoes = stoi(valor());
        else if (opcao == "--bloco")
            p.bloco = stoi(valor());
        else if (opcao == "--semente")
        {
            p.semente = static_cast<unsigned int>(stoul(valor()));
            p.sementeInformada = true;
        }
        else if (opcao == "--csv")
            p.csv = valor();
        else if (opcao == "--saida")
            p.saida = valor();
        else if (opcao == "--arestas")
            p.imprimirArestas = true;
        else
            throw invalid_argument("Opcao desconhecida: " + opcao);
    }

    if (p.iteracoes == -1)
    {
        p.iteracoes = (p.algoritmo == "reativo") ? 300 : 30;
    }

    return p;
}

// Semente baseada na data/hora (milissegundos desde 1970).
// E chamada uma unica vez no programa, e so quando --semente nao e informada.
static unsigned int gerarSementeDataHora()
{
    auto agora = chrono::system_clock::now().time_since_epoch();
    return static_cast<unsigned int>(
        chrono::duration_cast<chrono::milliseconds>(agora).count());
}

static string nomeDoArquivo(const string &caminho)
{
    size_t pos = caminho.find_last_of("/\\");
    return (pos == string::npos) ? caminho : caminho.substr(pos + 1);
}

static string paraTexto(double valor)
{
    ostringstream ss;
    ss << valor;
    return ss.str();
}

static string juntarAlfas(const vector<double> &alfas)
{
    string texto;
    for (size_t i = 0; i < alfas.size(); i++)
    {
        if (i > 0)
            texto += ",";
        texto += paraTexto(alfas[i]);
    }
    return texto;
}

int main(int argc, char *argv[])
{
    Parametros p;

    try
    {
        p = lerParametros(argc, argv);
    }
    catch (const exception &e)
    {
        cerr << "Erro: " << e.what() << "\n\n";
        imprimirUso(argv[0]);
        return 1;
    }

    try
    {
        Grafo grafo = Leitor::lerInstancia(p.instancia);

        unsigned int semente = p.sementeInformada ? p.semente : gerarSementeDataHora();

        cout << "Instancia: " << p.instancia
             << " (" << grafo.getNumVertices() << " vertices)\n"
             << "Algoritmo: " << p.algoritmo << "\n"
             << "Semente: " << semente << "\n";

        // Colunas do CSV que dependem do algoritmo
        string colunaAlfa, colunaIteracoes, colunaBloco, colunaMedia, colunaAlfaMelhor;

        Solucao solucao(grafo.getNumVertices());

        auto inicio = chrono::steady_clock::now();

        if (p.algoritmo == "guloso")
        {
            Guloso guloso;
            solucao = guloso.executar(grafo);
        }
        else if (p.algoritmo == "randomizado")
        {
            GulosoRandomizado randomizado(semente);
            solucao = randomizado.executar(grafo, p.alfa, p.iteracoes);

            colunaAlfa = paraTexto(p.alfa);
            colunaIteracoes = to_string(p.iteracoes);
            colunaMedia = paraTexto(randomizado.getMediaIteracoes());
        }
        else
        {
            GulosoRandomizadoReativo reativo(semente);
            solucao = reativo.executar(grafo, p.alfas, p.iteracoes, p.bloco);

            colunaAlfa = juntarAlfas(p.alfas);
            colunaIteracoes = to_string(p.iteracoes);
            colunaBloco = to_string(p.bloco);
            colunaMedia = paraTexto(reativo.getMediaIteracoes());
            colunaAlfaMelhor = paraTexto(reativo.getAlphaDaMelhor());

            cout << "Probabilidades finais:";
            for (size_t i = 0; i < p.alfas.size(); i++)
            {
                cout << " " << p.alfas[i] << "=" << reativo.getProbabilidades()[i]
                     << " (" << reativo.getUsos()[i] << "x)";
            }
            cout << "\nAlfa da melhor solucao: " << colunaAlfaMelhor << "\n";
        }

        auto fim = chrono::steady_clock::now();
        double segundos = chrono::duration<double>(fim - inicio).count();

        int folhas = solucao.contarFolhas();

        // Toda solucao passa pelo verificador antes de ir para o CSV
        Verificador verificador;
        bool valida = verificador.verificar(grafo, solucao, folhas);

        SaidaSolucao::imprimirTerminal(grafo.getNumVertices(), solucao.getArestas(), folhas, p.imprimirArestas);

        if (!colunaMedia.empty())
        {
            cout << "Media das construcoes: " << colunaMedia << "\n";
        }

        cout << "Tempo: " << segundos << " s\n"
             << "Verificador: " << (valida ? "solucao VALIDA" : "solucao INVALIDA") << "\n";

        if (!p.saida.empty())
        {
            SaidaSolucao::salvarArquivo(grafo.getNumVertices(), solucao.getArestas(), p.saida);
        }

        SaidaSolucao::registrarCSV(p.csv, nomeDoArquivo(p.instancia), p.algoritmo,
                                   colunaAlfa, colunaIteracoes, colunaBloco, semente,
                                   segundos, folhas, colunaMedia, colunaAlfaMelhor, valida);

        return valida ? 0 : 2;
    }
    catch (const exception &e)
    {
        cerr << "Erro: " << e.what() << endl;
        return 1;
    }
}
