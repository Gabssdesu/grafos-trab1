#!/usr/bin/env python3
"""Roda todos os experimentos do trabalho e grava cada execucao em um CSV.

Para cada instancia:
  - guloso:      10 execucoes
  - randomizado: 10 execucoes para cada alfa em ALFAS (30 construcoes cada)
  - reativo:     10 execucoes (300 construcoes, blocos de 30)

Cada execucao e um processo separado do ./trab2 com uma semente diferente,
gerada a partir da data/hora (milissegundos) e passada com --semente.
O proprio ./trab2 verifica a solucao e grava a linha no CSV.

Uso (na raiz do repositorio, no Linux):
    make
    python3 experimentos/rodar_experimentos.py [--workers 6] [--csv experimentos/resultados.csv]
"""

import argparse
import glob
import os
import shutil
import subprocess
import sys
import tempfile
import time
from concurrent.futures import ThreadPoolExecutor

EXECUCOES = 10
ALFAS = ["0.1", "0.2", "0.3"]
ITER_RANDOMIZADO = 30
ITER_REATIVO = 300
BLOCO = 30
ALFAS_REATIVO = "0.05,0.1,0.15,0.2,0.3,0.4,0.5"


def listar_instancias():
    arquivos = sorted(glob.glob("instancias/*/*.txt"))
    return [a for a in arquivos if not a.endswith("Metadata.txt")]


def montar_comandos(instancias):
    base_semente = int(time.time() * 1000)  # data/hora em ms
    contador = 0
    comandos = []

    def semente():
        nonlocal contador
        contador += 1
        return str((base_semente + contador) % 2**32)

    for inst in instancias:
        for _ in range(EXECUCOES):
            comandos.append(["./trab2", inst, "guloso", "--semente", semente()])
        for alfa in ALFAS:
            for _ in range(EXECUCOES):
                comandos.append(["./trab2", inst, "randomizado", "--alfa", alfa,
                                 "--iteracoes", str(ITER_RANDOMIZADO),
                                 "--semente", semente()])
        for _ in range(EXECUCOES):
            comandos.append(["./trab2", inst, "reativo", "--alfas", ALFAS_REATIVO,
                             "--iteracoes", str(ITER_REATIVO), "--bloco", str(BLOCO),
                             "--semente", semente()])
    return comandos


def juntar_csvs(pasta_tmp, quantidade, destino):
    """Junta os CSVs individuais (cabecalho + 1 linha cada) em `destino`."""
    novo = not os.path.exists(destino) or os.path.getsize(destino) == 0
    with open(destino, "a") as saida:
        for k in range(quantidade):
            caminho = os.path.join(pasta_tmp, f"{k:06d}.csv")
            if not os.path.exists(caminho):
                continue  # execucao que falhou antes de gravar
            with open(caminho) as f:
                linhas = f.read().splitlines()
            if novo:
                saida.write(linhas[0] + "\n")
                novo = False
            for linha in linhas[1:]:
                saida.write(linha + "\n")
    shutil.rmtree(pasta_tmp)
    print(f"Resultados em {destino}")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--workers", type=int, default=max(1, (os.cpu_count() or 2) // 2))
    parser.add_argument("--csv", default="experimentos/resultados.csv")
    parser.add_argument("--filtro", default="", help="so instancias cujo caminho contem este texto")
    args = parser.parse_args()

    if not os.path.exists("./trab2"):
        sys.exit("Compile antes com: make")

    instancias = [i for i in listar_instancias() if args.filtro in i]
    comandos = montar_comandos(instancias)

    # Cada execucao grava o proprio CSV numa pasta temporaria; no fim eles sao
    # juntados em ordem. Varios processos fazendo append no mesmo arquivo podem
    # corromper linhas (aconteceu em /mnt/c no WSL), entao evitamos isso.
    pasta_tmp = tempfile.mkdtemp(prefix="exp_csv_")
    for k, cmd in enumerate(comandos):
        cmd += ["--csv", os.path.join(pasta_tmp, f"{k:06d}.csv")]
    print(f"{len(instancias)} instancias, {len(comandos)} execucoes, {args.workers} em paralelo")

    falhas = []
    feitos = 0
    inicio = time.time()

    def rodar(cmd):
        r = subprocess.run(cmd, capture_output=True, text=True)
        return cmd, r.returncode, r.stderr.strip()

    with ThreadPoolExecutor(max_workers=args.workers) as pool:
        for cmd, codigo, erro in pool.map(rodar, comandos):
            feitos += 1
            if codigo != 0:
                falhas.append((" ".join(cmd), codigo, erro))
            if feitos % 200 == 0 or feitos == len(comandos):
                print(f"  {feitos}/{len(comandos)}  ({time.time() - inicio:.0f}s)", flush=True)

    juntar_csvs(pasta_tmp, len(comandos), args.csv)

    if falhas:
        print(f"\n{len(falhas)} execucoes falharam (codigo 2 = reprovada no verificador):")
        for cmd, codigo, erro in falhas[:20]:
            print(f"  [{codigo}] {cmd}\n      {erro}")
        sys.exit(1)

    print("Todas as execucoes terminaram e foram aprovadas pelo verificador.")


if __name__ == "__main__":
    main()
