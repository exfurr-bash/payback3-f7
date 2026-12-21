#!/usr/bin/env bash
set -u
cd -- "$(dirname -- "$0")" || exit 1
name=${0##*/}
case "$name" in
    "Play with graphics.sh"|"Jogar com gráficos.sh") mode=graphics; log=Graficos ;;
    "Play Realistic.sh"|"Jogar Realista.sh") mode=realistic; log=Realista ;;
    *) mode=menu; log=Menu ;;
esac

# The Wine profile API writes the language as a number in the F7 section.
if [[ -z ${PB3_LANG:-} && -f PB3-F7.ini ]]; then
    PB3_LANG=$(awk -F= '
        /^\[/ { section = (tolower($0) ~ /^\[f7\][[:space:]]*$/) }
        section && tolower($1) ~ /^[[:space:]]*language[[:space:]]*$/ {
            print ($2+0==1 ? "pt-BR" : "en"); exit
        }
    ' PB3-F7.ini)
fi
export PB3_LANG=${PB3_LANG:-en}
msg() {
    case "${PB3_LANG,,}" in
        pt|pt-br|pt_br) printf '%s' "$2" ;;
        *) printf '%s' "$1" ;;
    esac
}

debug=0
quality=0
while (( $# )); do
    case "$1" in
        --debug) debug=1 ;;
        --quality|--qualidade) [[ $mode == graphics ]] || break; quality=1 ;;
        --balanced|--equilibrado) [[ $mode == graphics ]] || break; quality=0 ;;
        --help|-h)
            printf '%s %s ' "$(msg 'Usage' 'Uso')" "$name"
            if [[ $mode == graphics ]]; then msg '[--balanced|--quality] ' '[--equilibrado|--qualidade] '; fi
            msg '[--debug] [-- game arguments]' '[--debug] [-- argumentos do jogo]'
            echo
            msg 'F7 opens the menu. Choose Language / Idioma to change languages.' 'F7 abre o menu. Selecione Language / Idioma para trocar de idioma.'
            echo
            exit 0 ;;
        --) shift; break ;;
        *) break ;;
    esac
    shift
done
case "$mode" in
    menu) game='./Payback 3 - Menu.exe'; profile='F7' ;;
    realistic) game='./Payback 3 - Graficos Realista.exe'; profile=$(msg 'Realistic' 'Realista') ;;
    graphics)
        if (( quality )); then
            game='./Payback 3 - Graficos Qualidade.exe'
            profile=$(msg 'Quality' 'Qualidade')
        else
            game='./Payback 3 - Graficos Equilibrado.exe'
            profile=$(msg 'Balanced' 'Equilibrado')
        fi ;;
esac

fps_summary() {
    LC_ALL=C awk -v lang="${PB3_LANG,,}" '
    BEGIN { pt=(lang=="pt" || lang=="pt-br" || lang=="pt_br") }
    /GPU scaling: target=/ { config=$0; sub(/^.*GPU scaling: /,"",config); sub(/\r$/,"",config) }
    /Frame [0-9]+: [0-9.]+ fps, worst [0-9.]+ ms, .*scene=[0-9]+%/ {
        sub(/^.*Frame [0-9]+: /,"")
        fps=$1+0
        ms=$4+0
        sub(/^.*scene=/,"")
        scale=$0+0
        if (!n || fps<minfps) minfps=fps
        if (ms>worst) worst=ms
        if (!n || scale<minscale) minscale=scale
        if (fps<8) slow++
        if (ms>125) spikes++
        n++
    }
    END {
        if (config!="") print (pt ? "[PB3] Configuração informada pelo jogo | " : "[PB3] Game settings | ") config
        if (!n) { print (pt ? "[PB3] O jogo não registrou blocos de FPS nesta sessão." : "[PB3] The game logged no FPS samples this session."); exit }
        printf (pt ? "[PB3] Blocos de 120 quadros = %d | menor média %.1f FPS | menor escala %d%%\n" : "[PB3] 120-frame samples = %d | lowest average %.1f FPS | lowest scale %d%%\n"),n,minfps,minscale
        printf (pt ? "[PB3] Blocos com média abaixo de 8 FPS = %d | com algum quadro acima de 125 ms = %d | pior quadro %.1f ms\n" : "[PB3] Samples averaging below 8 FPS = %d | with a frame over 125 ms = %d | worst frame %.1f ms\n"),slow,spikes,worst
        if (slow) print (pt ? "[PB3] Confira a escala adaptativa no F10 e as opções de textura." : "[PB3] Check adaptive resolution with F10 and review texture settings.")
    }' Payback3.log
}

launch() {
    printf '[PB3] %s | %s | %s\n' "$(date '+%Y-%m-%d %H:%M:%S')" "$profile" "$(msg 'F7 opens the menu' 'F7 abre o menu')"
    if [[ ! -f "$game" || ! -f libpayback3.so || ! -d assets ]]; then
        printf '[PB3] %s %s\n' "$(msg 'Missing game files for' 'Faltam arquivos para executar')" "$game" >&2
        return 2
    fi
    if ! command -v wine >/dev/null; then
        printf '[PB3] %s\n' "$(msg 'Wine was not found in PATH.' 'Wine não encontrado no PATH.')" >&2
        return 127
    fi
    local before after rc
    if [[ $mode == realistic ]]; then
        printf '[PB3] %s\n' "$(msg 'F10 toggles native and adaptive resolution.' 'F10 alterna entre resolução nativa e adaptativa.')"
        before=$(stat -c '%i %y %s' -- Payback3.log 2>/dev/null || true)
    fi
    if (( debug )); then
        local default
        default=$(msg 'default' 'padrão')
        printf '[PB3] %s PB3-%s.log | PB3_NO_AF=%s PB3_LOW_AF=%s PB3_NATIVE_SCALE=%s\n' "$(msg 'Debug log' 'Log de diagnóstico')" "$log" "${PB3_NO_AF:-$default}" "${PB3_LOW_AF:-$default}" "${PB3_NATIVE_SCALE:-$default}"
        wine --version
    fi
    if ! python3 -B ./salvar.py; then
        printf '[PB3] %s\n' "$(msg 'Starting without a new backup. Check Python 3, salvar.py and free space.' 'Iniciando sem uma nova cópia. Confira o Python 3, salvar.py e o espaço livre.')" >&2
    fi
    PB3_MENU_DEBUG="$debug" wine "$game" "$@"
    rc=$?
    if [[ $mode == realistic ]]; then
        after=$(stat -c '%i %y %s' -- Payback3.log 2>/dev/null || true)
        if [[ -n $after && $after != "$before" ]]; then fps_summary; fi
    fi
    printf '[PB3] %s %d.\n' "$(msg 'Wine exited with code' 'Wine encerrado com código')" "$rc"
    return "$rc"
}
if (( debug )); then
    umask 077
    if [[ -f PB3-$log.log ]]; then
        mv -f -- "PB3-$log.log" "PB3-$log-anterior.log" || exit 1
    fi
    launch "$@" 2>&1 | tee "PB3-$log.log"
    result=("${PIPESTATUS[@]}")
    if (( result[1] != 0 )); then
        printf '[PB3] %s PB3-%s.log.\n' "$(msg 'Could not write' 'Falha ao gravar')" "$log" >&2
        exit 1
    fi
    exit "${result[0]}"
fi
launch "$@"
