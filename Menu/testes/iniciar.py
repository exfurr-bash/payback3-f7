"""Valida a seleção dos executáveis e as cópias sem abrir o jogo real."""
from pathlib import Path
from tempfile import TemporaryDirectory
from subprocess import run
from zipfile import ZipFile
import os,shutil,sys

root=Path(__file__).resolve().parents[2]
fontes={
    'salvar.py':root/'Menu/salvar.py',
    'Jogar com mod.sh':root/'Menu/iniciar.sh',
    'Jogar com gráficos.sh':root/'Graficos/iniciar.sh',
    'Jogar Realista.sh':root/'Graficos/iniciar-realista.sh',
}
for instalado in [Path(arg).resolve() for arg in sys.argv[1:]] or [None]:
    def origem(nome):
        return instalado/nome if instalado else fontes[nome]
    with TemporaryDirectory() as tmp:
        p=Path(tmp)
        (p/'assets').mkdir()
        (p/'libpayback3.so').touch()
        (p/'game-data').mkdir()
        shutil.copy2(origem('salvar.py'),p/'salvar.py')
        wine=p/'wine'
        wine.write_text('''#!/usr/bin/env bash
if [[ "$1" == --version ]]; then echo "Teste de inicialização";exit 0;fi
[[ "$1" == "$JOGO_TESTADO" && "$2" == 'com espaço' && "$PB3_MENU_DEBUG" == 1 ]] || exit 21
test -f "game-data/Payback.ini" || exit 22
echo 'Frame 121: 7.8 fps, worst 153.0 ms, stalls >50ms=7/120, scene=70%' > Payback3.log
exit 17
''')
        wine.chmod(0o755)
        for i,(arquivo,opcao,executavel) in enumerate([
              ('Jogar com mod.sh',[],'Menu'),
              ('Jogar com gráficos.sh',[],'Graficos Equilibrado'),
              ('Jogar com gráficos.sh',['--qualidade'],'Graficos Qualidade'),
              ('Jogar Realista.sh',[],'Graficos Realista')]):
            script=p/arquivo
            shutil.copy2(origem(arquivo),script)
            run(['bash','-n',str(script)],check=True)
            jogo=f'Payback 3 - {executavel}.exe'
            if instalado: assert (instalado/jogo).is_file()
            (p/jogo).touch()
            (p/'game-data/Payback.ini').write_bytes(bytes([65+i]))
            ambiente=dict(os.environ,PATH=tmp+':'+os.environ['PATH'],JOGO_TESTADO='./'+jogo)
            t=run([script,'--debug',*opcao,'com espaço'],env=ambiente,text=True,capture_output=True)
            assert t.returncode==17 and 'Progresso salvo' in t.stdout,t
            backups=sorted((p/'Backups F7').glob('partida-*.zip'))
            assert len(backups)==i+1
            with ZipFile(backups[-1]) as z:
                assert z.read('game-data/Payback.ini')==bytes([65+i])
            if 'Realista' in arquivo:assert '8 FPS = 1' in t.stdout
        print(instalado.name if instalado else 'Fontes','OK: quatro inicializações simuladas, diagnóstico, backup e código de saída.')
