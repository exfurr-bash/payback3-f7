# Correção de compatibilidade da beta 1.2.1

[English](compatibility.md) · **Português (Brasil)**

As betas 1.3 e 1.4 já corrigem o salvamento. Use esta ferramenta somente na beta 1.2.1.

A implementação de `open_memstream` já faz parte do F7. Use a ferramenta independente somente para testar a correção sem o menu. Feche o jogo e faça uma cópia de segurança de `game-data` antes de testar.

Na raiz do repositório, defina a variável `JOGO` com a pasta da beta 1.2.1 conforme o [guia de instalação](../README.pt-BR.md) e execute os comandos abaixo.

```bash
clang -target x86_64-pc-windows-msvc -O2 -ffreestanding -fno-builtin \
    -fno-stack-protector -funwind-tables -Wall -Wextra -Werror \
    -c Menu/memstream.c -o Compat/memstream.obj
PB3_LANG=pt-BR python3 -B Compat/apply.py "$JOGO"
(cd "$JOGO" && wine "./Payback 3 - Compat.exe")
```

A ferramenta verifica o executável e a biblioteca pelo SHA-256. O arquivo de saída preserva o original. Para uma instalação anterior que já tenha `Payback 3 - Mod.exe` da beta, a opção `--mod-antigo` gera `Payback 3 - Mod Fix.exe` separadamente.

A implementação usa um arquivo temporário da biblioteca de execução para acumular os dados. Nas chamadas a `fflush` e `fclose`, ela atualiza o buffer e o tamanho expostos ao jogo. As outras chamadas seguem para o código original. O comportamento cobre os casos de uso observados no porte e depende da disponibilidade de `tmpfile()` no Windows ou Wine.

O comando `sh testar.sh` inclui um teste nativo de escrita binária, reposicionamento, fechamento, buffers vazios e múltiplos fluxos. Confira o salvamento e a leitura de uma partida descartável antes de usar um perfil importante.
