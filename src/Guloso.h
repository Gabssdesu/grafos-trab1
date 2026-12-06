#ifndef GULOSO_H
#define GULOSO_H

#include "Construtivo.h"

class Guloso : public Construtivo
{
private:
	int selecionarRaiz(const Grafo &grafo);

protected:
	int selecionarCandidato(const Grafo &grafo, const std::vector<int> &ganho, const std::vector<int> &candidatos) override;

public:
	Solucao executar(const Grafo &grafo);
};

#endif