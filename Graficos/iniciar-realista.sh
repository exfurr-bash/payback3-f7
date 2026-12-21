#!/usr/bin/env bash
set -u
cd -- "$(dirname -- "$0")" || exit 1
jogo='./Payback 3 - Graficos Realista.exe'
debug=0
while (( $# )); do
    case "$1" in
        --debug) debug=1 ;;
        --help|-h)
            printf 'Uso: %s [--debug] [-- argumentos do jogo]\n' "$0"
            echo 'F7 abre o menu. F10 alterna entre escala adaptativa e nativa.'
            exit 0 ;;
        --) shift; break ;;
        *) break ;;
    esac
    shift
done

resumo_fps() {
    LC_ALL=C awk '
    /GPU scaling: target=/ { config=$0; sub(/^.*GPU scaling: /,"",config); sub(/\r$/,"",config) }
    /Frame [0-9]+: [0-9.]+ fps, worst [0-9.]+ ms, .*scene=[0-9]+%/ {
        sub(/^.*Frame [0-9]+: /,"")
        fps=$1+0
        ms=$4+0
        sub(/^.*scene=/,"")
        escala=$0+0
        if (!n || fps<minfps) minfps=fps
        if (ms>pior) pior=ms
        if (!n || escala<minesc) minesc=escala
        if (fps<8) lentos++
        if (ms>125) picos++
        n++
    }
    END {
        if (config!="") print "[PB3] Configuração informada pelo jogo | " config
        if (!n) { print "[PB3] O jogo não registrou blocos de FPS nesta sessão."; exit }
        printf "[PB3] Blocos de 120 quadros = %d | menor média %.1f FPS | menor escala %d%%\n", n,minfps,minesc
        printf "[PB3] Blocos com média abaixo de 8 FPS = %d | com algum quadro acima de 125 ms = %d | pior quadro %.1f ms\n",lentos,picos,pior
        if (lentos) print "[PB3] Confira a escala adaptativa no F10 e as opções de textura."
    }' Payback3.log
}

inicio() {
    echo '[PB3] Realista | F7 menu | F10 resolução nativa ou adaptativa'
    if [[ ! -f "$jogo" || ! -f libpayback3.so || ! -d assets ]]; then
        echo '[PB3] A instalação do jogo está incompleta.' >&2
        return 2
    fi
    if ! command -v wine >/dev/null; then
        echo '[PB3] Wine não encontrado no PATH.' >&2
        return 127
    fi
    local antes depois rc
    antes=$(stat -c '%i %y %s' -- Payback3.log 2>/dev/null || true)
    if (( debug )); then
        wine --version
        printf '[PB3] %s | PB3_NATIVE_SCALE=%s\n' "$jogo" "${PB3_NATIVE_SCALE-padrão}"
    fi
    if ! python3 -B ./salvar.py; then
        echo '[PB3] Iniciando sem uma nova cópia. Confira o Python 3, salvar.py e o espaço livre.' >&2
    fi
    PB3_MENU_DEBUG="$debug" wine "$jogo" "$@"
    rc=$?
    depois=$(stat -c '%i %y %s' -- Payback3.log 2>/dev/null || true)
    if [[ -n "$depois" && "$depois" != "$antes" ]]; then
        resumo_fps
    fi
    printf '[PB3] Wine encerrado com código %d.\n' "$rc"
    return "$rc"
}
if (( debug )); then
    umask 077
    if [[ -f PB3-Realista.log ]]; then
        mv -f -- PB3-Realista.log PB3-Realista-anterior.log || exit 1
    fi
    inicio "$@" 2>&1 | tee PB3-Realista.log
    resultado=("${PIPESTATUS[@]}")
    if (( resultado[1] != 0 )); then
        echo '[PB3] Falha ao gravar PB3-Realista.log.' >&2
        exit 1
    fi
    exit "${resultado[0]}"
fi
inicio "$@"
