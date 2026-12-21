"""Build the F7 mod for a local installation without replacing existing files."""
import argparse
from hashlib import sha256
import os
from pathlib import Path
import subprocess
import tempfile

from Graficos import gerar
from Menu import montar
from Menu.pb3_i18n import tr

RAIZ = Path(__file__).resolve().parent


def arquivos(jogo, graficos, trabalho):
    subprocess.run(['sh', RAIZ/'Menu/compilar.sh', trabalho], check=True)
    versao, menu = montar.construir(jogo, trabalho)
    print(tr('Detected build —', 'Base reconhecida —'), versao)
    yield montar.NOME, menu, 0o644
    yield 'salvar.py', (RAIZ/'Menu/salvar.py').read_bytes(), 0o644
    yield 'pb3_i18n.py', (RAIZ/'Menu/pb3_i18n.py').read_bytes(), 0o644
    launcher = (RAIZ/'Menu/launch.sh').read_bytes()
    for name in ('Play with F7.sh', 'Jogar com mod.sh'):
        yield name, launcher, 0o755
    if graficos:
        for perfil in gerar.PERFIS:
            dados = gerar.gerar(menu, perfil, versao == '1.2.1 Beta')
            yield gerar.nome(perfil), dados, 0o644
        for name in ('Play with graphics.sh', 'Play Realistic.sh', 'Jogar com gráficos.sh', 'Jogar Realista.sh'):
            yield name, launcher, 0o755


def instalar(jogo, graficos, verificar):
    if not jogo.is_dir():
        raise ValueError(tr(f'Game folder not found at {jogo}', f'Pasta do jogo ausente em {jogo}'))
    if jogo == RAIZ or RAIZ in jogo.parents:
        raise ValueError(tr('Keep the game installation outside the repository.', 'Mantenha a instalação do jogo fora do repositório.'))
    with tempfile.TemporaryDirectory() as tmp:
        trabalho = Path(tmp)
        pendentes = []
        # Check all destinations for conflicts before publishing any output.
        for nome, dados, modo in arquivos(jogo, graficos, trabalho):
            destino = jogo/nome
            if destino.is_symlink():
                raise ValueError(tr(f'The destination is a symlink. Preserved {destino}', f'O destino é um link. Arquivo preservado em {destino}'))
            if destino.exists():
                if destino.read_bytes() != dados:
                    raise ValueError(tr(f'File differs. Move it before installing to {destino}', f'Conteúdo diferente. Mova o arquivo antes de instalar em {destino}'))
                if modo == 0o755 and not os.access(destino, os.X_OK):
                    raise ValueError(tr(f'Missing execute permission on {destino}', f'Falta permissão de execução em {destino}'))
                print(tr('Verified —', 'Conferido —'), nome)
            elif verificar:
                raise ValueError(tr(f'Missing file at {destino}', f'Arquivo ausente em {destino}'))
            else:
                (trabalho/nome).write_bytes(dados)
                pendentes.append((destino, modo, sha256(dados).digest()))

        for destino, modo, digest in pendentes:
            # A hard link prevents replacement if another process creates the destination.
            with tempfile.NamedTemporaryFile(dir=jogo, delete=False) as f:
                parcial = Path(f.name)
                try:
                    f.write((trabalho/destino.name).read_bytes())
                    f.flush()
                    os.fsync(f.fileno())
                    parcial.chmod(modo)
                    if sha256(parcial.read_bytes()).digest() != digest:
                        raise OSError(tr(f'Write error at {destino}', f'Erro de gravação em {destino}'))
                    os.link(parcial, destino)
                finally:
                    parcial.unlink(missing_ok=True)
            print(tr('Installed —', 'Instalado —'), destino.name)


def main():
    parser = argparse.ArgumentParser(description=tr(__doc__,
        'Compila o F7 para uma instalação local e preserva os arquivos existentes.'))
    parser.add_argument('folder', type=Path, metavar=tr('GAME_DIR', 'PASTA_DO_JOGO'),
                        help=tr('folder containing Payback 3.exe and libpayback3.so',
                                'pasta com Payback 3.exe e libpayback3.so'))
    parser.add_argument('--graphics', '--graficos', action='store_true',
                        help=tr('include all three graphics profiles', 'incluir os três perfis gráficos'))
    parser.add_argument('--verify', '--verificar', action='store_true',
                        help=tr('compare files without installing', 'comparar sem instalar'))
    args = parser.parse_args()
    try:
        instalar(args.folder.expanduser().resolve(), args.graphics, args.verify)
    except (ValueError, OSError, KeyError, subprocess.CalledProcessError) as error:
        parser.exit(1, tr('Failed to prepare F7. ', 'Falha ao preparar o F7. ') + str(error) + '\n')


if __name__ == '__main__':
    main()
