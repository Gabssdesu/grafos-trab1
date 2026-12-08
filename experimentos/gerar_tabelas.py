#!/usr/bin/env python3
"""Consolida experimentos/resultados.csv nas tabelas do relatorio.

Para cada instancia e cada algoritmo (guloso, randomizado com cada alfa, reativo):
  - melhor solucao das 10 execucoes
  - media das melhores solucoes das 10 execucoes
  - tempo medio das 10 execucoes

Se existir experimentos/referencias.csv (colunas "instancia;max", com o valor
Max das Tabelas S1/S2 do artigo), calcula tambem os desvios percentuais
    desvio = (Max - z) / Max * 100
(positivo = pior que a literatura; Tabela 2 usa a melhor, Tabela 3 a media).

Saidas em experimentos/tabelas/: resumo.csv e tabelas.tex (linhas para colar
no LaTeX).

Uso: python3 experimentos/gerar_tabelas.py [--csv experimentos/resultados.csv]
"""

import argparse
import csv
import os
import re
from collections import defaultdict
from statistics import mean

PASTA = os.path.dirname(os.path.abspath(__file__))


def chave_algoritmo(linha):
    if linha["algoritmo"] == "randomizado":
        return "rand " + linha["alfa"]
    return linha["algoritmo"]


def ordem_instancia(nome):
    # V0030_d10 -> (30, 10); Arasbaran vai para o fim
    m = re.match(r"V(\d+)_d(\d+)", nome)
    return (0, int(m.group(1)), int(m.group(2))) if m else (1, 0, 0)


def latex(nome):
    return nome.replace("_", r"\_")


def fmt(valor, casas=2):
    return "--" if valor is None else f"{valor:.{casas}f}"


def escrever_markdown(caminho, instancias, algoritmos, resumo, referencias):
    """Tabelas completas por instancia em Markdown (o GitHub mostra formatado).

    O relatorio traz as tabelas resumidas e aponta para este arquivo.
    """
    nomes = {"guloso": "Guloso", "reativo": "Reativo"}
    cab = [nomes[a] if a in nomes else "Rand. α=" + a.split()[1] for a in algoritmos]

    def br(v, casas):
        return f"{v:.{casas}f}".replace(".", ",")

    def secao(titulo, explicacao, campo, casas, melhor, so_com_referencia):
        linhas = [f"## {titulo}", "", explicacao, "",
                  "| Instância | Literatura | " + " | ".join(cab) + " |",
                  "|---|---:|" + "---:|" * len(algoritmos)]
        colunas = defaultdict(list)
        for inst in instancias:
            if so_com_referencia and inst not in referencias:
                continue
            vals = [resumo[(inst, a)][campo] for a in algoritmos]
            for a, v in zip(algoritmos, vals):
                colunas[a].append(v)
            alvo = None if melhor is None else (max(vals) if melhor == "max" else min(vals))
            cel = [f"**{br(v, casas)}**" if alvo is not None and abs(v - alvo) < 1e-9 else br(v, casas)
                   for v in vals]
            lit = br(referencias[inst], 0) if inst in referencias else "–"
            linhas.append(f"| {inst} | {lit} | " + " | ".join(cel) + " |")
        if so_com_referencia or melhor is None:
            medias = [mean(colunas[a]) for a in algoritmos]
            linhas.append("| **Média** | | " + " | ".join(br(v, casas) for v in medias) + " |")
        return "\n".join(linhas) + "\n\n"

    texto = (
        "# Tabelas completas dos experimentos\n\n"
        "Resultados por instância das 4.800 execuções (10 por instância e por algoritmo; "
        "o randomizado com α = 0,1, 0,2 e 0,3). Todas as soluções foram aprovadas pelo verificador. "
        "Gerado por `experimentos/gerar_tabelas.py` a partir de "
        "[`resultados.csv`](../resultados.csv).\n\n"
        "**Literatura**: maior número de folhas reportado por Hosseinmardi, Farvaresh e Kamalabadi (2022), "
        "coluna Max das Tabelas S1 e S2 do material suplementar "
        "([referencias.csv](../referencias.csv)). A instância Arasbaran_Real_Case não tem valor de referência.\n\n"
        "Em negrito, o melhor valor entre os algoritmos implementados em cada instância.\n\n"
        "- [Desvio da melhor solução](#desvio-percentual-da-melhor-solução)\n"
        "- [Desvio da média](#desvio-percentual-da-média)\n"
        "- [Tempo médio](#tempo-médio-de-execução-s)\n"
        "- [Melhor solução (folhas)](#melhor-solução-número-de-folhas)\n"
        "- [Média das melhores soluções (folhas)](#média-das-melhores-soluções-número-de-folhas)\n\n"
    )
    if referencias:
        texto += secao("Desvio percentual da melhor solução",
                       "Desvio = (Literatura − z) / Literatura × 100, com z = melhor solução das 10 execuções. "
                       "Valores negativos indicam mais folhas que a referência.",
                       "dev_melhor", 2, "min", True)
        texto += secao("Desvio percentual da média",
                       "Mesmo cálculo, com z = média das melhores soluções das 10 execuções.",
                       "dev_media", 2, "min", True)
    texto += secao("Tempo médio de execução (s)", "Média das 10 execuções, em segundos.",
                   "tempo", 4, None, False)
    texto += secao("Melhor solução (número de folhas)", "Maior número de folhas entre as 10 execuções.",
                   "melhor", 0, "max", False)
    texto += secao("Média das melhores soluções (número de folhas)",
                   "Média do número de folhas das melhores soluções das 10 execuções.",
                   "media", 1, "max", False)

    with open(caminho, "w", encoding="utf-8", newline="\n") as f:
        f.write(texto)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--csv", default=os.path.join(PASTA, "resultados.csv"))
    parser.add_argument("--referencias", default=os.path.join(PASTA, "referencias.csv"))
    args = parser.parse_args()

    grupos = defaultdict(list)
    reprovadas = 0

    with open(args.csv, newline="") as f:
        for linha in csv.DictReader(f, delimiter=";"):
            if linha["verificado"] != "sim":
                reprovadas += 1
                continue  # so entram nas tabelas solucoes aprovadas
            inst = linha["instancia"].removesuffix(".txt")
            grupos[(inst, chave_algoritmo(linha))].append(linha)

    if reprovadas:
        print(f"ATENCAO: {reprovadas} execucoes reprovadas no verificador foram descartadas.")

    referencias = {}
    if os.path.exists(args.referencias):
        with open(args.referencias, newline="") as f:
            for linha in csv.DictReader(f, delimiter=";"):
                referencias[linha["instancia"].removesuffix(".txt")] = float(linha["max"])

    instancias = sorted({i for i, _ in grupos}, key=ordem_instancia)
    algoritmos = sorted({a for _, a in grupos},
                        key=lambda a: (a != "guloso", a == "reativo", a))

    resumo = {}
    for (inst, alg), linhas in grupos.items():
        folhas = [int(l["folhas"]) for l in linhas]
        r = {
            "n": len(folhas),
            "melhor": max(folhas),
            "media": mean(folhas),
            "tempo": mean(float(l["tempo_s"]) for l in linhas),
        }
        if alg == "reativo":
            alfas = [l["alfa_melhor"] for l in linhas]
            # em empate, fica o menor alfa (deterministico)
            r["alfa_mais_comum"] = max(sorted(set(alfas), key=float), key=alfas.count)
        ref = referencias.get(inst)
        r["dev_melhor"] = None if ref is None else (ref - r["melhor"]) / ref * 100
        r["dev_media"] = None if ref is None else (ref - r["media"]) / ref * 100
        resumo[(inst, alg)] = r

    incompletos = [k for k, r in resumo.items() if r["n"] != 10]
    if incompletos:
        print(f"ATENCAO: {len(incompletos)} combinacoes sem exatamente 10 execucoes, ex.: {incompletos[:3]}")

    saida = os.path.join(PASTA, "tabelas")
    os.makedirs(saida, exist_ok=True)

    with open(os.path.join(saida, "resumo.csv"), "w", newline="") as f:
        w = csv.writer(f, delimiter=";")
        w.writerow(["instancia", "literatura", "algoritmo", "execucoes", "melhor", "media",
                    "tempo_medio_s", "desvio_melhor_%", "desvio_media_%", "alfa_mais_comum_reativo"])
        for inst in instancias:
            for alg in algoritmos:
                r = resumo.get((inst, alg))
                if r:
                    w.writerow([inst, referencias.get(inst, ""), alg, r["n"], r["melhor"],
                                f"{r['media']:.2f}", f"{r['tempo']:.6f}",
                                fmt(r["dev_melhor"]), fmt(r["dev_media"]),
                                r.get("alfa_mais_comum", "")])

    nomes = {"guloso": "Guloso", "reativo": "Reativo"}
    cab = " & ".join(nomes[a] if a in nomes else r"$\alpha$=" + a.split()[1] for a in algoritmos)

    def tabela(titulo, campo, casas, com_literatura=False, media_final=True):
        linhas = [f"% {titulo}", f"% Instancia & {'Literatura & ' if com_literatura else ''}{cab} \\\\"]
        colunas = defaultdict(list)
        for inst in instancias:
            vals = []
            for alg in algoritmos:
                v = resumo.get((inst, alg), {}).get(campo)
                vals.append(fmt(v, casas))
                if v is not None:
                    colunas[alg].append(v)
            lit = f"{fmt(referencias.get(inst), 0)} & " if com_literatura else ""
            linhas.append(f"{latex(inst)} & {lit}" + " & ".join(vals) + r" \\")
        if media_final and colunas:
            lit = "-- & " if com_literatura else ""
            linhas.append(r"\hline")
            linhas.append(r"\textbf{M\'edia} & " + lit +
                          " & ".join(fmt(mean(colunas[a]), casas) if colunas[a] else "--"
                                     for a in algoritmos) + r" \\")
        return "\n".join(linhas) + "\n"

    with open(os.path.join(saida, "tabelas.tex"), "w") as f:
        f.write(tabela("Tabela 1a - melhor solucao das 10 execucoes (folhas)", "melhor", 0, True, False))
        f.write("\n")
        f.write(tabela("Tabela 1b - media das melhores solucoes das 10 execucoes (folhas)", "media", 2, True, False))
        f.write("\n")
        if referencias:
            f.write(tabela("Tabela 2 - desvio % da melhor solucao em relacao a literatura", "dev_melhor", 2))
            f.write("\n")
            f.write(tabela("Tabela 3 - desvio % da media em relacao a literatura", "dev_media", 2))
            f.write("\n")
        else:
            f.write("% Tabelas 2 e 3 (desvios) dependem de experimentos/referencias.csv\n\n")
        f.write(tabela("Tabela 4 - tempo medio das 10 execucoes (s)", "tempo", 4))

    escrever_markdown(os.path.join(saida, "TABELAS_COMPLETAS.md"), instancias, algoritmos,
                      resumo, referencias)

    print(f"{len(instancias)} instancias x {len(algoritmos)} algoritmos -> {saida}")
    if not referencias:
        print("Sem referencias.csv: desvios nao calculados.")
    else:
        faltando = [i for i in instancias if i not in referencias]
        if faltando:
            print(f"Sem valor de referencia para {len(faltando)} instancias, ex.: {faltando[:5]}")
        negativos = [k for k, r in resumo.items() if r["dev_melhor"] is not None and r["dev_melhor"] < 0]
        if negativos:
            print(f"Desvio NEGATIVO (melhor que a literatura) em {len(negativos)} combinacoes, "
                  f"ex.: {negativos[:3]} -- conferir com o verificador e com a coluna opt")


if __name__ == "__main__":
    main()
