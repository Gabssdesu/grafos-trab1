#ifndef GULOSO_RANDOMIZADO_REATIVO_H
#define GULOSO_RANDOMIZADO_REATIVO_H

#include "GulosoRandomizado.h"

#include <vector>

// Guloso randomizado reativo.
// Em vez de um alpha fixo, recebe uma lista de alphas. A cada iteracao sorteia
// um deles segundo uma probabilidade p_i e, a cada bloco de iteracoes,
// recalcula as probabilidades: alphas que geraram arvores com mais folhas
// (em media) passam a ser sorteados com mais frequencia.
//
// Reaproveita a LRC e a escolha de raiz do GulosoRandomizado: a unica
// diferenca e que alphaAtual muda a cada iteracao.
class GulosoRandomizadoReativo : public GulosoRandomizado
{
private:
    // expoente que amplia a diferenca entre as medias (Prais e Ribeiro, 2000)
    static constexpr double DELTA = 10.0;

    std::vector<double> alphas;
    std::vector<double> probabilidades;
    std::vector<double> somaFolhas;
    std::vector<int> usos;

    double alphaDaMelhor;

    int sortearIndiceAlpha();

    void atualizarProbabilidades(int melhorFolhas);

public:
    GulosoRandomizadoReativo(unsigned int semente);

    Solucao executar(
        const Grafo &grafo,
        const std::vector<double> &alphas,
        int iteracoes,
        int tamanhoBloco
    );

    // alpha usado na construcao que gerou a melhor solucao
    double getAlphaDaMelhor() const;

    // probabilidades de cada alpha ao final da execucao
    const std::vector<double> &getProbabilidades() const;

    // quantas vezes cada alpha foi sorteado
    const std::vector<int> &getUsos() const;
};

#endif
