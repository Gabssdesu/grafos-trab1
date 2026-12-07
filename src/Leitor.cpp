#include "Leitor.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <set>
#include <utility>

Grafo Leitor::lerInstancia(const string &caminhoArquivo)
{
	ifstream arquivo(caminhoArquivo);

	if (!arquivo.is_open())
	{
		throw runtime_error("Erro ao abrir o arquivo: " + caminhoArquivo);
	}

	string linha;
	int numVertices, numArestas;

	if (!getline(arquivo, linha))
	{
		throw runtime_error("Arquivo vazio ou inválido.");
	}

	size_t pos = linha.find(':');

	if (pos == string::npos)
	{
		throw runtime_error("Formato inválido para quantidade de vértices.");
	}

	numVertices = stoi(linha.substr(pos + 1));

	if (!getline(arquivo, linha))
	{
		throw runtime_error("Quantidade de arestas não encontrada.");
	}

	pos = linha.find(':');

	if (pos == string::npos)
	{
		throw runtime_error("Formato inválido para quantidade de arestas.");
	}

	numArestas = stoi(linha.substr(pos + 1));

	if (numVertices <= 0 || numArestas < 0)
	{
		throw runtime_error("Quantidade de vértices ou arestas inválida.");
	}

	Grafo grafo(numVertices);

	getline(arquivo, linha);

	set<pair<int, int>> jaInseridas;
	int arestasLidas = 0;

	while (arestasLidas < numArestas && getline(arquivo, linha))
	{
		if (linha.empty())
		{
			continue;
		}

		stringstream ss(linha);
		string idAresta, segundo, terceiro;
		int origem, destino;

		if (!(ss >> idAresta >> segundo))
		{
			continue;
		}

		if (ss >> terceiro)
		{
			// Caso normal: "e123  45  67"
			origem = stoi(segundo);
			destino = stoi(terceiro);
		}
		else
		{
			// As instancias usam colunas de largura fixa. A partir da aresta
			// e1000000 (so na V2000_d70) o id encosta no primeiro vertice:
			// "e1000002853  1760" = aresta e1000002, vertices 853 e 1760.
			// O id e sempre "e" + numero da aresta, entao separamos por ele.
			string idEsperado = "e" + to_string(arestasLidas + 1);

			if (idAresta.size() <= idEsperado.size() ||
				idAresta.compare(0, idEsperado.size(), idEsperado) != 0)
			{
				throw runtime_error("Linha de aresta em formato invalido: " + linha);
			}

			origem = stoi(idAresta.substr(idEsperado.size()));
			destino = stoi(segundo);
			idAresta = idEsperado;
		}

		if (origem < 1 || origem > numVertices || destino < 1 || destino > numVertices)
		{
			throw runtime_error("Aresta com vértice inválido: " + idAresta);
		}

		arestasLidas++;

		int u = origem - 1;
		int v = destino - 1;

		if (u == v)
		{
			continue;
		}

		if (u > v)
		{
			swap(u, v);
		}
		if (!jaInseridas.insert({u, v}).second)
		{
			continue;
		}

		grafo.adicionarAresta(u, v);
	}

	if (arestasLidas != numArestas)
	{
		throw runtime_error("Quantidade de arestas lidas diferente da informada.");
	}

	return grafo;
}