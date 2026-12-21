"""Back up local saves before launch, keeping installations separate."""
from datetime import datetime, timezone
from hashlib import sha256
from pathlib import Path
if __package__:
    from .pb3_i18n import tr
else:
    from pb3_i18n import tr
from tempfile import NamedTemporaryFile
from zipfile import ZipFile, ZIP_DEFLATED, BadZipFile
import os, re, sys, fcntl

FORMATO = re.compile(r'partida-\d{8}-\d{12}-[a-f0-9]{12}\.zip')
MARCA = b'PB3 F7 v1 '


def coletar(base):
    pasta = base/'game-data'
    if not pasta.is_dir() or pasta.is_symlink():
        raise ValueError(tr('The game-data folder is missing or is a symlink', 'Pasta game-data ausente ou indireta'))
    itens = {}
    for p in sorted(pasta.iterdir()):
        if p.suffix.lower() != '.sav' and p.name.lower() != 'payback.ini':
            continue
        if p.is_symlink() or not p.is_file():
            raise ValueError(tr('Invalid save file', 'Arquivo de progresso inválido'))
        b = p.read_bytes()
        if not b:
            raise ValueError(tr('Empty save file. Kept the previous backups.', 'Save vazio, cópias anteriores mantidas'))
        itens['game-data/'+p.name] = b
    return itens


def copiar(base):
    diretorio = base/'Backups F7'
    if diretorio.is_symlink():
        raise ValueError(tr('The backup directory is a symlink', 'Pasta de backup indireta'))
    diretorio.mkdir(mode=0o700,exist_ok=True)
    fd = os.open(diretorio,os.O_RDONLY | os.O_DIRECTORY | os.O_NOFOLLOW)
    try:
        fcntl.flock(fd,fcntl.LOCK_EX)
        arquivos = coletar(base)
        if not arquivos:
            return
        h = sha256()
        for n,b in arquivos.items():
            h.update(n.encode()+b'\0'+sha256(b).digest())
        codigo = h.hexdigest()
        marca = MARCA+codigo.encode('ascii')
        validos = []
        for f in sorted(diretorio.iterdir(), reverse=True):
            if f.is_symlink() or not f.is_file() or not FORMATO.fullmatch(f.name):
                continue
            try:
                with ZipFile(f) as z:
                    if not z.comment.startswith(MARCA) or z.testzip() is not None:
                        continue
                    if not validos and z.comment == marca and set(z.namelist())==set(arquivos) and all(
                            z.read(n)==b for n,b in arquivos.items()):
                        return
                    validos.append(f)
            except (BadZipFile, OSError):
                continue
        instante = datetime.now(timezone.utc).strftime('%Y%m%d-%H%M%S%f')
        destino = diretorio/f'partida-{instante}-{codigo[:12]}.zip'
        with NamedTemporaryFile(dir=diretorio,delete=False) as f:
            tmp = Path(f.name)
        try:
            with ZipFile(tmp,'w',compression=ZIP_DEFLATED) as z:
                z.comment = marca
                for n,b in arquivos.items():
                    z.writestr(n,b)
            with ZipFile(tmp) as z:
                if not all(z.read(n)==b for n,b in arquivos.items()) or coletar(base)!=arquivos:
                    raise ValueError(tr('The save files changed during backup', 'O progresso mudou durante a cópia'))
            with tmp.open('rb') as f:
                os.fsync(f.fileno())
            os.link(tmp,destino)
            os.fsync(fd)
        finally:
            tmp.unlink(missing_ok=True)
        for antigo in validos[4:]:
            antigo.unlink()
        print(tr('[PB3] Progress backed up to', '[PB3] Progresso salvo em'),destino.name)
    finally:
        os.close(fd)


if __name__=='__main__':
    try:
        copiar(Path(__file__).resolve().parent)
    except Exception as erro:
        print(tr('[PB3] Could not back up progress.', '[PB3] Falha no backup de progresso.'),erro,file=sys.stderr)
        sys.exit(1)
