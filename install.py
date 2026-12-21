"""Build the F7 mod for a local installation without replacing existing files."""
import argparse
from hashlib import sha256
import os
from pathlib import Path
import subprocess
import tempfile

from Graphics import generate
from Menu import build
from Menu.pb3_i18n import tr

ROOT = Path(__file__).resolve().parent


def plus_launcher(launcher):
    # Specialize the display names, executable and log together. Keep the
    # original scripts byte-identical so upgrades can be purely additive.
    return launcher.replace(b'Realistic', b'Realistic+').replace(b'Realista', b'Realista+')


def outputs(game_dir, graphics, work_dir):
    subprocess.run(['sh', ROOT/'Menu/compile.sh', work_dir], check=True)
    version, menu = build.build_menu(game_dir, work_dir)
    print(tr('Detected build —', 'Base reconhecida —'), version)
    yield build.OUTPUT_NAME, menu, 0o644
    # Preserve the installed filename used by existing Wine launchers.
    yield 'salvar.py', (ROOT/'Menu/backup.py').read_bytes(), 0o644
    yield 'pb3_i18n.py', (ROOT/'Menu/pb3_i18n.py').read_bytes(), 0o644
    launcher = (ROOT/'Menu/launch.sh').read_bytes()
    for name in ('Play with F7.sh', 'Jogar com mod.sh'):
        yield name, launcher, 0o755
    if graphics:
        for profile in generate.PROFILES:
            data = generate.build_profile(menu, profile, version)
            yield generate.filename(profile), data, 0o644
        for name in ('Play with graphics.sh', 'Play Realistic.sh', 'Jogar com gráficos.sh', 'Jogar Realista.sh'):
            yield name, launcher, 0o755
        for name in ('Play Realistic+.sh', 'Jogar Realista+.sh'):
            yield name, plus_launcher(launcher), 0o755


def install(game_dir, graphics, verify):
    if not game_dir.is_dir():
        raise ValueError(tr(f'Game folder not found at {game_dir}', f'Pasta do jogo ausente em {game_dir}'))
    if game_dir == ROOT or ROOT in game_dir.parents:
        raise ValueError(tr('Keep the game installation outside the repository.', 'Mantenha a instalação do jogo fora do repositório.'))
    with tempfile.TemporaryDirectory() as tmp:
        work_dir = Path(tmp)
        pending = []
        # Check all destinations for conflicts before publishing any output.
        for name, data, mode in outputs(game_dir, graphics, work_dir):
            destination = game_dir/name
            if destination.is_symlink():
                raise ValueError(tr(f'The destination is a symlink. Preserved {destination}', f'O destino é um link. Arquivo preservado em {destination}'))
            if destination.exists():
                if destination.read_bytes() != data:
                    raise ValueError(tr(f'File differs. Move it before installing to {destination}', f'Conteúdo diferente. Mova o arquivo antes de instalar em {destination}'))
                if mode == 0o755 and not os.access(destination, os.X_OK):
                    raise ValueError(tr(f'Missing execute permission on {destination}', f'Falta permissão de execução em {destination}'))
                print(tr('Verified —', 'Conferido —'), name)
            elif verify:
                raise ValueError(tr(f'Missing file at {destination}', f'Arquivo ausente em {destination}'))
            else:
                (work_dir/name).write_bytes(data)
                pending.append((destination, mode, sha256(data).digest()))

        for destination, mode, digest in pending:
            # A hard link prevents replacement if another process creates the destination.
            with tempfile.NamedTemporaryFile(dir=game_dir, delete=False) as f:
                partial = Path(f.name)
                try:
                    f.write((work_dir/destination.name).read_bytes())
                    f.flush()
                    os.fsync(f.fileno())
                    partial.chmod(mode)
                    if sha256(partial.read_bytes()).digest() != digest:
                        raise OSError(tr(f'Write error at {destination}', f'Erro de gravação em {destination}'))
                    os.link(partial, destination)
                finally:
                    partial.unlink(missing_ok=True)
            print(tr('Installed —', 'Instalado —'), destination.name)


def main():
    parser = argparse.ArgumentParser(description=tr(__doc__,
        'Compila o F7 para uma instalação local e preserva os arquivos existentes.'))
    parser.add_argument('folder', type=Path, metavar=tr('GAME_DIR', 'PASTA_DO_JOGO'),
                        help=tr('folder containing Payback 3.exe and libpayback3.so',
                                'pasta com Payback 3.exe e libpayback3.so'))
    parser.add_argument('--graphics', '--graficos', action='store_true',
                        help=tr('include all four graphics profiles', 'incluir os quatro perfis gráficos'))
    parser.add_argument('--verify', '--verificar', action='store_true',
                        help=tr('compare files without installing', 'comparar sem instalar'))
    args = parser.parse_args()
    try:
        install(args.folder.expanduser().resolve(), args.graphics, args.verify)
    except (ValueError, OSError, KeyError, subprocess.CalledProcessError) as error:
        parser.exit(1, tr('Failed to prepare F7. ', 'Falha ao preparar o F7. ') + str(error) + '\n')


if __name__ == '__main__':
    main()
