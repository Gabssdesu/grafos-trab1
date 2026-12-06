
#ifndef GULOSO_RANDOMIZADO_H
#define GULOSO_RANDOMIZADO_H

#include "Construtivo.h"

#include <random>

class GulosoRandomizado : public Construtivo
{
private:
    double alphaAtual;
    std::mt19937 gerador;

    int selecionarRaiz(const Grafo &grafo);

protected:
    int selecionarCandidato(
        const Grafo &grafo,
        const std::vector<int> &ganho,
        const std::vector<int> &candidatos
    ) override;

public:
    GulosoRandomizado(unsigned int semente);

    Solucao executar(
        const Grafo &grafo,
        double alpha,
        int iteracoes
    );
};

#endif