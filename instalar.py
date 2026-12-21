"""Compila o F7 para uma instalação local e preserva os arquivos existentes."""
import argparse
from hashlib import sha256
import os
from pathlib import Path
import subprocess
import tempfile

from Graficos import gerar
from Menu import montar

RAIZ = Path(__file__).resolve().parent


def arquivos(jogo, graficos, trabalho):
    subprocess.run(['sh', RAIZ/'Menu/compilar.sh', trabalho], check=True)
    versao, menu = montar.construir(jogo, trabalho)
    print('Base reconhecida —', versao)
    yield montar.NOME, menu, 0o644
    yield 'salvar.py', (RAIZ/'Menu/salvar.py').read_bytes(), 0o644
    yield 'Jogar com mod.sh', (RAIZ/'Menu/iniciar.sh').read_bytes(), 0o755
    if graficos:
        for perfil in gerar.PERFIS:
            dados = gerar.gerar(menu, perfil, versao == '1.2.1 Beta')
            yield gerar.nome(perfil), dados, 0o644
        yield 'Jogar com gráficos.sh', (RAIZ/'Graficos/iniciar.sh').read_bytes(), 0o755
        yield 'Jogar Realista.sh', (RAIZ/'Graficos/iniciar-realista.sh').read_bytes(), 0o755


def instalar(jogo, graficos, verificar):
    if not jogo.is_dir():
        raise ValueError(f'Pasta do jogo ausente em {jogo}')
    if jogo == RAIZ or RAIZ in jogo.parents:
        raise ValueError('Mantenha a instalação do jogo fora do repositório.')
    with tempfile.TemporaryDirectory() as tmp:
        trabalho = Path(tmp)
        pendentes = []
        # Checar todos os conflitos antes de publicar a primeira saída.
        for nome, dados, modo in arquivos(jogo, graficos, trabalho):
            destino = jogo/nome
            if destino.is_symlink():
                raise ValueError(f'O destino é um link. Arquivo preservado em {destino}')
            if destino.exists():
                if destino.read_bytes() != dados:
                    raise ValueError(f'Conteúdo diferente. Mova o arquivo antes de instalar em {destino}')
                if modo == 0o755 and not os.access(destino, os.X_OK):
                    raise ValueError(f'Falta permissão de execução em {destino}')
                print('Conferido —', nome)
            elif verificar:
                raise ValueError(f'Arquivo ausente em {destino}')
            else:
                (trabalho/nome).write_bytes(dados)
                pendentes.append((destino, modo, sha256(dados).digest()))

        for destino, modo, digest in pendentes:
            # Um link físico só é criado quando o nome ainda está livre.
            with tempfile.NamedTemporaryFile(dir=jogo, delete=False) as f:
                parcial = Path(f.name)
                try:
                    f.write((trabalho/destino.name).read_bytes())
                    f.flush()
                    os.fsync(f.fileno())
                    parcial.chmod(modo)
                    if sha256(parcial.read_bytes()).digest() != digest:
                        raise OSError(f'Erro de gravação em {destino}')
                    os.link(parcial, destino)
                finally:
                    parcial.unlink(missing_ok=True)
            print('Instalado —', destino.name)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('pasta', type=Path, help='pasta com Payback 3.exe e libpayback3.so')
    parser.add_argument('--graficos', action='store_true', help='incluir os três perfis gráficos')
    parser.add_argument('--verificar', action='store_true', help='comparar sem instalar')
    args = parser.parse_args()
    try:
        instalar(args.pasta.expanduser().resolve(), args.graficos, args.verificar)
    except (ValueError, OSError, KeyError, subprocess.CalledProcessError) as erro:
        parser.exit(1, f'Falha ao preparar o F7. {erro}\n')


if __name__ == '__main__':
    main()
