#include "GulosoRandomizadoReativo.h"

#include <cmath>
#include <stdexcept>

GulosoRandomizadoReativo::GulosoRandomizadoReativo(unsigned int semente)
    : GulosoRandomizado(semente), alphaDaMelhor(0.0)
{
}

// Sorteia o indice de um alpha de acordo com as probabilidades atuais
int GulosoRandomizadoReativo::sortearIndiceAlpha()
{
    std::discrete_distribution<int> distribuicao(
        probabilidades.begin(), probabilidades.end()
    );

    return distribuicao(gerador);
}

// Recalcula as probabilidades ao fim de um bloco.
// Problema de maximizacao: q_i = (media_i / melhor)^DELTA, p_i = q_i / soma(q).
// Quanto mais perto a media de um alpha estiver da melhor solucao, maior q_i.
void GulosoRandomizadoReativo::atualizarProbabilidades(int melhorFolhas)
{
    int m = alphas.size();

    std::vector<double> q(m, 0.0);
    double somaQ = 0.0;

    for (int i = 0; i < m; i++)
    {
        double media = somaFolhas[i] / usos[i];

        q[i] = std::pow(media / melhorFolhas, DELTA);
        somaQ += q[i];
    }

    if (somaQ <= 0.0)
    {
        return; // mantem as probabilidades atuais
    }

    for (int i = 0; i < m; i++)
    {
        probabilidades[i] = q[i] / somaQ;
    }
}

Solucao GulosoRandomizadoReativo::executar(
    const Grafo &grafo,
    const std::vector<double> &listaAlphas,
    int iteracoes,
    int tamanhoBloco)
{
    if (listaAlphas.empty())
    {
        throw std::invalid_argument("Lista de alphas vazia.");
    }

    for (double alpha : listaAlphas)
    {
        if (alpha < 0.0 || alpha > 1.0)
        {
            throw std::invalid_argument("Todo alpha deve estar entre 0 e 1.");
        }
    }

    if (tamanhoBloco <= 0)
    {
        throw std::invalid_argument("Tamanho do bloco invalido.");
    }

    int m = listaAlphas.size();

    if (iteracoes < m)
    {
        throw std::invalid_argument(
            "O numero de iteracoes deve ser ao menos a quantidade de alphas."
        );
    }

    alphas = listaAlphas;
    probabilidades.assign(m, 1.0 / m); // comeca com todos iguais
    somaFolhas.assign(m, 0.0);
    usos.assign(m, 0);

    Solucao melhorSolucao(grafo.getNumVertices());
    int melhorFolhas = -1;
    double somaTotal = 0.0;

    for (int it = 0; it < iteracoes; it++)
    {
        // Fim de um bloco: atualiza as probabilidades com o que foi aprendido
        if (it > 0 && it % tamanhoBloco == 0)
        {
            atualizarProbabilidades(melhorFolhas);
        }

        // As m primeiras iteracoes usam cada alpha uma vez, para que todos
        // tenham uma media antes da primeira atualizacao. Depois, sorteio.
        int indice = (it < m) ? it : sortearIndiceAlpha();

        alphaAtual = alphas[indice];

        int raiz = selecionarRaiz(grafo);

        Solucao solucaoAtual = construir(grafo, raiz);

        int folhas = solucaoAtual.contarFolhas();

        somaFolhas[indice] += folhas;
        usos[indice]++;
        somaTotal += folhas;

        if (folhas > melhorFolhas)
        {
            melhorFolhas = folhas;
            melhorSolucao = solucaoAtual;
            alphaDaMelhor = alphaAtual;
        }
    }

    mediaIteracoes = somaTotal / iteracoes;

    return melhorSolucao;
}

double GulosoRandomizadoReativo::getAlphaDaMelhor() const
{
    return alphaDaMelhor;
}

const std::vector<double> &GulosoRandomizadoReativo::getProbabilidades() const
{
    return probabilidades;
}

const std::vector<int> &GulosoRandomizadoReativo::getUsos() const
{
    return usos;
}
