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