#include "Guloso.h"

int Guloso::selecionarRaiz(const Grafo &grafo)
{
	int raiz = 0;
	int maiorGrau = grafo.getGrau(0);

	for (int i = 1; i < grafo.getNumVertices(); i++)
	{
		int grau = grafo.getGrau(i);

		if (grau > maiorGrau)
		{
			maiorGrau = grau;
			raiz = i;
		}
	}

	return raiz;
}

int Guloso::selecionarCandidato(const Grafo &grafo, const std::vector<int> &ganho, const std::vector<int> &candidatos)
{
	int melhorCandidato = candidatos[0];

	for (int candidato : candidatos)
	{
		if (ganho[candidato] > ganho[melhorCandidato])
		{
			melhorCandidato = candidato;
		}
	}

	return melhorCandidato;
}

Solucao Guloso::executar(const Grafo &grafo)
{
	int raiz = selecionarRaiz(grafo);

	return construir(grafo, raiz);
}