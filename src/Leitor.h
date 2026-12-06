#ifndef LEITOR_H
#define LEITOR_H

#include "Grafo.h"
#include <string>

using namespace std;

class Leitor
{
public:
	static Grafo lerInstancia(const string &caminhoArquivo);
};

#endif