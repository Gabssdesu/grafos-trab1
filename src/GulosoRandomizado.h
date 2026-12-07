
#ifndef GULOSO_RANDOMIZADO_H
#define GULOSO_RANDOMIZADO_H

#include "Construtivo.h"

#include <random>

class GulosoRandomizado : public Construtivo
{
protected:
    // protected (e nao private) para o reativo reaproveitar a LRC
    double alphaAtual;
    std::mt19937 gerador;

    // media das folhas de todas as construcoes da ultima execucao
    double mediaIteracoes;

    int selecionarRaiz(const Grafo &grafo);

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

    double getMediaIteracoes() const;
};

#endif