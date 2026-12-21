"""Test both sets of launcher names using a temporary directory and a fake Wine."""
import os
from pathlib import Path
import shutil
from subprocess import run
import sys
from tempfile import TemporaryDirectory
from zipfile import ZipFile

root = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(root))
from install import plus_launcher

launches = [
    ('Play with F7.sh', 'Jogar com mod.sh', [], [], 'Menu'),
    ('Play with graphics.sh', 'Jogar com gráficos.sh', [], [], 'Graficos Equilibrado'),
    ('Play with graphics.sh', 'Jogar com gráficos.sh', ['--quality'], ['--qualidade'], 'Graficos Qualidade'),
    ('Play Realistic.sh', 'Jogar Realista.sh', [], [], 'Graficos Realista'),
    ('Play Realistic+.sh', 'Jogar Realista+.sh', [], [], 'Graficos Realista+'),
]
for installation in [Path(arg).resolve() for arg in sys.argv[1:]] or [None]:
    with TemporaryDirectory() as tmp:
        folder = Path(tmp)
        (folder/'assets').mkdir()
        (folder/'libpayback3.so').touch()
        (folder/'game-data').mkdir()
        for name in ('salvar.py', 'pb3_i18n.py'):
            source = 'backup.py' if name == 'salvar.py' else name
            shutil.copy2(installation/name if installation else root/'Menu'/source, folder/name)
        wine = folder/'wine'
        wine.write_text('''#!/usr/bin/env bash
if [[ "$1" == --version ]]; then echo "Test launcher"; exit 0; fi
[[ "$1" == "$EXPECTED_GAME" && "$2" == 'with spaces' && "$PB3_MENU_DEBUG" == 1 ]] || exit 21
test -f "game-data/Payback.ini" || exit 22
echo 'Frame 121: 7.8 fps, worst 153.0 ms, stalls >50ms=7/120, scene=70%' > Payback3.log
exit 17
''')
        wine.chmod(0o755)
        for pt in (0, 1):
            if pt:
                (folder/'PB3-F7.ini').write_bytes(b'[F7]\r\nLanguage=1\r\n')
            for i, (en_name, pt_name, en_args, pt_args, build) in enumerate(launches):
                name, args = (pt_name, pt_args) if pt else (en_name, en_args)
                script = folder/name
                shutil.copy2(installation/name if installation else root/'Menu/launch.sh', script)
                if not installation and build.endswith('+'):
                    script.write_bytes(plus_launcher(script.read_bytes()))
                run(['bash', '-n', script], check=True)
                exe = f'Payback 3 - {build}.exe'
                if installation:
                    assert (installation/exe).is_file()
                (folder/exe).touch()
                save = bytes([65 + len(launches)*pt + i])
                (folder/'game-data/Payback.ini').write_bytes(save)
                env = dict(os.environ, PATH=tmp+':'+os.environ['PATH'], EXPECTED_GAME='./'+exe)
                env.pop('PB3_LANG', None)
                help_text = run([script, '--help'], env=env, text=True, capture_output=True, check=True)
                assert ('Uso ' if pt else 'Usage ') in help_text.stdout
                result = run([script, '--debug', *args, 'with spaces'], env=env, text=True, capture_output=True)
                assert result.returncode == 17, result
                assert ('Progresso salvo' if pt else 'Progress backed up') in result.stdout, result
                assert ('Wine encerrado' if pt else 'Wine exited') in result.stdout, result
                backups = sorted((folder/'Backups F7').glob('partida-*.zip'))
                assert len(backups) == min(5, len(launches)*pt+i+1)
                with ZipFile(backups[-1]) as z:
                    assert z.read('game-data/Payback.ini') == save
                if build.startswith('Graficos Realista'):
                    assert (folder/('PB3-'+build.split()[1]+'.log')).is_file()
                    assert ('abaixo de 8 FPS = 1' if pt else 'below 8 FPS = 1') in result.stdout, result
        print('OK: ten simulated launches, both languages, debug logs, backups and exit codes.')
