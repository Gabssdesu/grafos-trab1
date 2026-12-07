#ifndef SAIDA_SOLUCAO_H
#define SAIDA_SOLUCAO_H

#include <vector>
#include <string>
#include <utility>

using namespace std;

class SaidaSolucao
{
public:
	static void imprimirTerminal(int numVertices, const vector<pair<int, int>> &arestas, int numFolhas, bool imprimirArestas = true);

	static void salvarArquivo(int numVertices, const vector<pair<int, int>> &arestas, const string &caminhoArquivo);

	static void registrarCSV(const string &caminhoCSV, const string &instancia, const string &algoritmo, const string &alfa, const string &iteracoes, const string &bloco, unsigned int semente, double tempoSegundos, int numFolhas, const string &mediaIteracoes, const string &alfaMelhor, bool verificado);
};

#endif