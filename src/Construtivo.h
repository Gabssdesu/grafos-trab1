#ifndef CONSTRUTIVO_H
#define CONSTRUTIVO_H

#include "Grafo.h"
#include "Solucao.h"

#include <vector>

class Construtivo
{
protected:
	virtual int selecionarCandidato(const Grafo &grafo, const std::vector<int> &ganho, const std::vector<int> &candidatos) = 0;

public:
	virtual ~Construtivo() = default;

	Solucao construir(const Grafo &grafo, int raiz);
};

#endif