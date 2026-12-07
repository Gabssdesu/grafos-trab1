#include "SaidaSolucao.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <stdexcept>

using namespace std;

void SaidaSolucao::imprimirTerminal(int numVertices, const vector<pair<int, int>> &arestas, int numFolhas, bool imprimirArestas)
{
	cout << "Vértices: " << numVertices
		 << " | Arestas na árvore: " << arestas.size()
		 << " | Folhas: " << numFolhas << "\n";

	if (!imprimirArestas)
	{
		return;
	}

	cout << "--- arestas (copiar para csacademy) ---\n";

	for (const auto &aresta : arestas)
	{
		cout << aresta.first + 1 << " " << aresta.second + 1 << "\n";
	}

	cout << "--- fim ---\n";
}

void SaidaSolucao::salvarArquivo(int numVertices, const vector<pair<int, int>> &arestas, const string &caminhoArquivo)
{
	ofstream arquivo(caminhoArquivo);

	if (!arquivo.is_open())
	{
		throw runtime_error("Erro ao criar arquivo de saida: " + caminhoArquivo);
	}

	for (int i = 1; i <= numVertices; i++)
	{
		arquivo << i << "\n";
	}

	for (const auto &aresta : arestas)
	{
		arquivo << aresta.first + 1 << " " << aresta.second + 1 << "\n";
	}
}

static string dataHoraAtual()
{
	time_t t = time(nullptr);
	ostringstream ss;
	ss << put_time(localtime(&t), "%Y-%m-%d %H:%M:%S");
	return ss.str();
}

void SaidaSolucao::registrarCSV(const string &caminhoCSV, const string &instancia, const string &algoritmo, const string &alfa, const string &iteracoes, const string &bloco, unsigned int semente, double tempoSegundos, int numFolhas, const string &mediaIteracoes, const string &alfaMelhor, bool verificado)
{
	bool arquivoNovo;

	{
		ifstream teste(caminhoCSV);
		arquivoNovo = !teste.good() || teste.peek() == ifstream::traits_type::eof();
	}

	ofstream arquivo(caminhoCSV, ios::app);
	
	if (!arquivo.is_open())
	{
		throw runtime_error("Erro ao abrir o CSV: " + caminhoCSV);
	}

	if (arquivoNovo)
	{
		arquivo << "data_hora;instancia;algoritmo;alfa;iteracoes;bloco;semente;tempo_s;folhas;media_iteracoes;alfa_melhor;verificado\n";
	}

	arquivo << dataHoraAtual() << ";"
			<< instancia << ";"
			<< algoritmo << ";"
			<< alfa << ";"
			<< iteracoes << ";"
			<< bloco << ";"
			<< semente << ";"
			<< fixed << setprecision(6) << tempoSegundos << ";"
			<< numFolhas << ";"
			<< mediaIteracoes << ";"
			<< alfaMelhor << ";"
			<< (verificado ? "sim" : "nao") << "\n";
}