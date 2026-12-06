#include "Construtivo.h"

#include <stdexcept>
#include <algorithm>

Solucao Construtivo::construir(const Grafo &grafo, int raiz)
{
	int n = grafo.getNumVertices();

	if (n <= 0)
	{
		throw std::invalid_argument("Grafo vazio.");
	}

	if (raiz < 0 || raiz >= n)
	{
		throw std::out_of_range("Raiz invalida.");
	}

	Solucao solucao(n);

	std::vector<bool> visitados(n, false);

	std::vector<int> ganho(n);

	for (int v = 0; v < n; v++)
	{
		ganho[v] = grafo.getGrau(v);
	}

	int quantidadeVisitados = 0;

	auto visitar = [&](int v)
	{
		visitados[v] = true;
		quantidadeVisitados++;

		for (int vizinho : grafo.getVizinhos(v))
		{
			ganho[vizinho]--;
		}
	};

	std::vector<int> candidatos;

	visitar(raiz);
	candidatos.push_back(raiz);

	while (quantidadeVisitados < n)
	{
		candidatos.erase(
			std::remove_if(
				candidatos.begin(),
				candidatos.end(),
				[&](int v)
				{ return ganho[v] == 0; }),
			candidatos.end());

		if (candidatos.empty())
		{
			throw std::runtime_error(
				"Nao existe arvore geradora: grafo desconexo.");
		}

		int atual = selecionarCandidato(grafo, ganho, candidatos);

		if (std::find(candidatos.begin(), candidatos.end(), atual) == candidatos.end())
		{
			throw std::runtime_error("Candidato selecionado invalido.");
		}

		for (int vizinho : grafo.getVizinhos(atual))
		{
			if (!visitados[vizinho])
			{
				solucao.adicionarAresta(atual, vizinho);

				visitar(vizinho);
				candidatos.push_back(vizinho);
			}
		}
	}

	return solucao;
}