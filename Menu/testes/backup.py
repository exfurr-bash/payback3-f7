from pathlib import Path
from tempfile import TemporaryDirectory
from zipfile import ZipFile
from concurrent.futures import ThreadPoolExecutor
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from salvar import copiar
with TemporaryDirectory() as tmp:
    r=Path(tmp)
    pasta=r/'game-data'
    pasta.mkdir()
    (pasta/'Payback.ini').write_bytes(b'perfil')
    (pasta/'device_id').write_bytes(b'fora')
    b=r/'Backups F7'
    copiar(r)
    (b/'outra.zip').write_bytes(b'intacto')
    for i in range(8):
        (pasta/'Campaign.sav').write_bytes(bytes([i]))
        with ThreadPoolExecutor(max_workers=2) as e:list(e.map(copiar,[r,r]))
    arqs=sorted(b.glob('partida-*.zip'))
    assert len(arqs)==5
    for i,p in enumerate(arqs,3):
        with ZipFile(p) as z:
            assert sorted(z.namelist())==['game-data/Campaign.sav','game-data/Payback.ini']
            assert z.read('game-data/Campaign.sav')==bytes([i])
        assert p.stat().st_mode&0o077==0
    (pasta/'Campaign.sav').write_bytes(b'')
    try:copiar(r)
    except ValueError:pass
    else:raise AssertionError()
    assert sorted(b.glob('partida-*.zip'))==arqs and (b/'outra.zip').read_bytes()==b'intacto'
    print('OK: cinco versões distintas, integridade, concorrência, erro de leitura e privacidade.')
