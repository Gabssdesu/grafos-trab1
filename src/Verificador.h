#ifndef VERIFICADOR_H
#define VERIFICADOR_H

#include "Grafo.h"
#include "Solucao.h"

class Verificador {
public:
    bool verificar(
        const Grafo& grafo,
        const Solucao& solucao,
        int valorReportado
    );

private:
    bool verificarArestas(
        const Grafo& grafo,
        const Solucao& solucao
    );

    bool verificarConectividade(
        const Grafo& grafo,
        const Solucao& solucao
    );

    bool verificarCiclos(
        const Grafo& grafo,
        const Solucao& solucao
    );
};

#endif