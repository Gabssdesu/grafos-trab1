
#include "GulosoRandomizado.h"

#include <algorithm>
#include <stdexcept>

// Inicializa o gerador aleatorio com a semente recebida
GulosoRandomizado::GulosoRandomizado(unsigned int semente)
    : alphaAtual(0.0), gerador(semente), mediaIteracoes(0.0)
{
}

// Seleciona aleatoriamente uma raiz entre os vertices de maior grau
int GulosoRandomizado::selecionarRaiz(const Grafo &grafo)
{
    int n = grafo.getNumVertices();

    if (n <= 0)
    {
        throw std::invalid_argument("Grafo vazio.");
    }

    int maiorGrau = grafo.getGrau(0);

    std::vector<int> candidatosRaiz;

    candidatosRaiz.push_back(0);

    for (int i = 1; i < n; i++)
    {
        int grau = grafo.getGrau(i);

        if (grau > maiorGrau)
        {
            maiorGrau = grau;
            candidatosRaiz.clear();
            candidatosRaiz.push_back(i);
        }
        else if (grau == maiorGrau)
        {
            candidatosRaiz.push_back(i);
        }
    }

    std::uniform_int_distribution<int> distribuicao(
        0, candidatosRaiz.size() - 1
    );

    return candidatosRaiz[distribuicao(gerador)];
}


// Seleciona um candidato aleatoriamente utilizando a LRC
int GulosoRandomizado::selecionarCandidato(
    const Grafo &grafo,
    const std::vector<int> &ganho,
    const std::vector<int> &candidatos)
{
    if (candidatos.empty())
    {
        throw std::runtime_error("Lista de candidatos vazia.");
    }

    int maiorGanho = ganho[candidatos[0]];
    int menorGanho = ganho[candidatos[0]];

    // Encontra o maior e o menor ganho
    for (int candidato : candidatos)
    {
        if (ganho[candidato] > maiorGanho)
        {
            maiorGanho = ganho[candidato];
        }

        if (ganho[candidato] < menorGanho)
        {
            menorGanho = ganho[candidato];
        }
    }

    // Calcula o limite da Lista Restrita de Candidatos
    double limite = maiorGanho -
        alphaAtual * (maiorGanho - menorGanho);

    std::vector<int> lrc;

    // Adiciona a LRC os candidatos que atingem o limite
    for (int candidato : candidatos)
    {
        if (ganho[candidato] >= limite)
        {
            lrc.push_back(candidato);
        }
    }

    // Sorteia um candidato da LRC
    std::uniform_int_distribution<int> distribuicao(
        0, lrc.size() - 1
    );

    return lrc[distribuicao(gerador)];
}


// Executa o guloso randomizado varias vezes
Solucao GulosoRandomizado::executar(
    const Grafo &grafo,
    double alpha,
    int iteracoes)
{
    if (alpha < 0.0 || alpha > 1.0)
    {
        throw std::invalid_argument("Alpha deve estar entre 0 e 1.");
    }

    if (iteracoes <= 0)
    {
        throw std::invalid_argument("Numero de iteracoes invalido.");
    }

    alphaAtual = alpha;

    Solucao melhorSolucao(grafo.getNumVertices());

    int maiorQuantidadeFolhas = -1;
    double somaFolhas = 0.0;

    for (int i = 0; i < iteracoes; i++)
    {
        int raiz = selecionarRaiz(grafo);

        Solucao solucaoAtual = construir(grafo, raiz);

        int quantidadeFolhas = solucaoAtual.contarFolhas();
        somaFolhas += quantidadeFolhas;

        if (quantidadeFolhas > maiorQuantidadeFolhas)
        {
            maiorQuantidadeFolhas = quantidadeFolhas;

            melhorSolucao = solucaoAtual;
        }
    }

    mediaIteracoes = somaFolhas / iteracoes;

    return melhorSolucao;
}

double GulosoRandomizado::getMediaIteracoes() const
{
    return mediaIteracoes;
}
