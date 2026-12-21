#!/usr/bin/env bash
set -u
cd -- "$(dirname -- "$0")" || exit 1
jogo='./Payback 3 - Menu.exe'
debug=0
if [[ ${1:-} == --debug ]]; then
    debug=1
    shift
fi
inicio() {
    printf '[PB3] %s | %s | F7 abre o menu\n' "$(date '+%Y-%m-%d %H:%M:%S')" "$jogo"
    if [[ ! -f "$jogo" || ! -f libpayback3.so || ! -d assets ]]; then
        echo '[PB3] Faltam arquivos. Use o inicializador na pasta do jogo.' >&2
        return 2
    fi
    if ! command -v wine >/dev/null; then
        echo '[PB3] Wine não encontrado no PATH.' >&2
        return 127
    fi
    if (( debug )); then
        echo '[PB3] Diagnóstico ativo. Procure as linhas [PB3] em PB3-Menu.log.'
        wine --version
    fi
    if ! python3 -B ./salvar.py; then
        echo '[PB3] Iniciando sem uma nova cópia. Confira o Python 3, salvar.py e o espaço livre.' >&2
    fi
    PB3_MENU_DEBUG="$debug" wine "$jogo" "$@"
    local rc=$?
    printf '[PB3] Wine encerrado com código %d.\n' "$rc"
    return "$rc"
}
if (( debug )); then
    umask 077
    if [[ -f PB3-Menu.log ]]; then
        mv -f -- PB3-Menu.log PB3-Menu-anterior.log || exit 1
    fi
    inicio "$@" 2>&1 | tee PB3-Menu.log
    resultado=("${PIPESTATUS[@]}")
    if (( resultado[1] != 0 )); then
        echo '[PB3] Falha ao gravar PB3-Menu.log.' >&2
        exit 1
    fi
    exit "${resultado[0]}"
fi
inicio "$@"
