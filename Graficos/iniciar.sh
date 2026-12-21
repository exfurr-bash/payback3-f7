#!/usr/bin/env bash
set -u
cd -- "$(dirname -- "$0")" || exit 1
perfil=Equilibrado
debug=0
while (( $# )); do
    case "$1" in
        --qualidade) perfil=Qualidade ;;
        --equilibrado) perfil=Equilibrado ;;
        --debug) debug=1 ;;
        --help|-h)
            printf 'Uso: %s [--equilibrado|--qualidade] [--debug] [-- argumentos do jogo]\n' "$0"
            exit 0 ;;
        --) shift; break ;;
        *) break ;;
    esac
    shift
done
jogo="./Payback 3 - Graficos $perfil.exe"
inicio() {
    printf '[PB3] %s | Gráficos %s | F7 abre o menu\n' "$(date '+%Y-%m-%d %H:%M:%S')" "$perfil"
    if [[ ! -f "$jogo" || ! -f libpayback3.so || ! -d assets ]]; then
        printf '[PB3] Faltam arquivos para executar %s.\n' "$jogo" >&2
        return 2
    fi
    if ! command -v wine >/dev/null; then
        echo '[PB3] Wine não encontrado no PATH.' >&2
        return 127
    fi
    if (( debug )); then
        printf '[PB3] %s | PB3_NO_AF=%s | PB3_LOW_AF=%s\n' "$jogo" "${PB3_NO_AF:-padrão}" "${PB3_LOW_AF:-padrão}"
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
    if [[ -f PB3-Graficos.log ]]; then
        mv -f -- PB3-Graficos.log PB3-Graficos-anterior.log || exit 1
    fi
    inicio "$@" 2>&1 | tee PB3-Graficos.log
    resultado=("${PIPESTATUS[@]}")
    if (( resultado[1] != 0 )); then
        echo '[PB3] Falha ao gravar PB3-Graficos.log.' >&2
        exit 1
    fi
    exit "${resultado[0]}"
fi
inicio "$@"
