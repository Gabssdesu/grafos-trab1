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
            r["alfa_mais_comum"] = max(set(alfas), key=alfas.count)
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
