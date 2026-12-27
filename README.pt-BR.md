# Payback 3 · Menu F7

[English](README.md) · **Português (Brasil)**

O F7 começa em inglês. Em uma partida local, acesse **F7 → Language / Idioma → Português (Brasil)**. A escolha fica em `PB3-F7.ini` e vale para todos os perfis. O inicializador lê essa preferência na próxima abertura.

Use `instalar.py` para ver as mensagens em português. Para outras ferramentas de terminal, defina `PB3_LANG=pt-BR`. Os comandos e os nomes dos inicializadores em português continuam disponíveis.

Mod independente para partidas locais no porte Windows x64 de Payback 3. Durante a partida, pressione **F7** para ajustar o clima e a hora, iniciar eventos, configurar o jogador e os veículos ou personalizar os atalhos. Os perfis gráficos são opcionais.

Este repositório contém os fontes do mod, os geradores, os inicializadores para Wine, os testes e os guias. Você precisa da sua própria instalação do jogo. Os executáveis, a biblioteca Android, os recursos gráficos e de áudio, os saves e os backups ficam fora do Git.

## Instalação no Linux x64

1. Feche o jogo. Para atualizar, mova os executáveis e scripts gerados pelo F7 anterior para outra pasta. Preserve `PB3-F7.ini` e `Backups F7`. Faça uma cópia de segurança de `game-data`. Mantenha a instalação do jogo fora da pasta do repositório.
2. Tenha Python 3.9 ou superior, Clang com destino Windows x64 e Bash. Para abrir o jogo no Linux, use Wine. Os perfis gráficos requerem também `spirv-dis`, `spirv-as` e `spirv-val` do SPIRV-Tools.
3. Na raiz do repositório, defina `JOGO` com o caminho da pasta que contém `Payback 3.exe`, `libpayback3.so` e `assets`. Escolha uma das duas instalações abaixo.

```bash
JOGO="/caminho/para/Payback 3 - 1.4 Beta"

# Menu F7 com o visual padrão
python3 -B instalar.py "$JOGO"

# Menu F7 e os quatro perfis gráficos
python3 -B instalar.py "$JOGO" --graficos
```

O instalador confere os hashes do executável e da biblioteca, compila o menu e cria os arquivos adicionais ao lado do jogo. Ele aceita as betas 1.4, 1.3 e 1.2.1 e a versão original listada em [Menu/build.py](Menu/build.py). Basta uma instalação. Se um arquivo de destino já tiver conteúdo diferente, mova-o para outra pasta e repita o comando. O original continua disponível em `Payback 3.exe`.

## Versão 1.4 Beta

Extraia o pacote completo da 1.4 em uma pasta separada. Guarde a instalação anterior como backup. Para continuar a campanha, feche as duas versões e copie os saves, `game-data/Payback.ini`, `game-data/pc-controls.ini` e `PB3-F7.ini` para os locais correspondentes. Mantenha o executável, o cache e os recursos da nova versão. Gere os cinco executáveis do F7 a partir da base 1.4 com `--graficos`.

O F7 preserva a leitura do mouse entre quadros, os novos controles de direção e os seis shaders de nuvens da 1.4. A escala manual da cena, o controle da câmera dos veículos e as fotos locais em PNG funcionam nas versões 1.3 e 1.4. Ambas usam o salvamento nativo do porte. Só a 1.2.1 precisa da correção de fluxo de memória incluída no mod.

**O suporte a controle na 1.4** funciona nos cinco executáveis do F7 com um controle XInput. Toque em **Back / View** para abrir o F7 e entre em **Controle** para ajustar a sensibilidade e a inversão. Veja os [comandos e as zonas mortas](docs/menu.pt-BR.md#controle-na-beta-14).

## Como jogar

Execute um inicializador por vez. Acrescente `--debug` para registrar o diagnóstico no terminal e em arquivo.

```bash
"$JOGO/Jogar com mod.sh"
"$JOGO/Jogar com gráficos.sh"
"$JOGO/Jogar com gráficos.sh" --qualidade
"$JOGO/Jogar Realista.sh" --debug
"$JOGO/Jogar Realista+.sh" --debug
```

| Atalho padrão | Ação |
| --- | --- |
| F7 | Abrir o menu |
| Shift + F7 | Alternar o clima |
| Ctrl + F7 | Restaurar clima e hora |
| Ctrl + F8 | Curar o jogador ou reparar o veículo |
| Ctrl + F9 | Frear o veículo |

**Moedas infinitas** começa ativada e usa o modo ilimitado do próprio jogo em partidas locais. Isso também suspende as pausas programadas para anúncios. Desmarque a opção para voltar ao saldo do perfil. As compras locais podem alterar seu progresso. Os efeitos de partida do menu são suspensos em salas online.

Os inicializadores tentam manter os cinco últimos estados distintos de progresso em `Backups F7`. Abrir um executável diretamente pula essa etapa. As preferências do mod ficam em `PB3-F7.ini`.

- [Menu, atalhos, limitações e recuperação do progresso](docs/menu.pt-BR.md)
- [Perfis Equilibrado, Qualidade, Realista e Realista+](docs/graphics.pt-BR.md)
- [Correção de compatibilidade da beta 1.2.1 sem o menu](docs/compatibility.pt-BR.md)

## Testes e verificação

Com GCC e Python, o primeiro comando testa o fluxo de arquivos temporários, as cópias de segurança e os cinco modos de inicialização nos dois idiomas com Wine simulado. O segundo acrescenta a compilação e os testes com a sua cópia do jogo. O terceiro recompila e compara os arquivos já instalados sem gravar na pasta do jogo. Omita `--graficos` para conferir apenas a instalação básica.

```bash
sh testar.sh
sh testar.sh "$JOGO"
python3 -B instalar.py "$JOGO" --graficos --verificar
python3 -B -m Graphics.test_sampling "$JOGO"
```

O último comando testa o filtro temporal nos quatro perfis e confere a contagem de raios, a normalização das amostras e os filtros de sombra do Realista+.

Os ensaios de integração rodam em Linux x64 e usam rotinas da cópia local com janela, entrada e entidades simuladas. Animações, física e desempenho precisam de avaliação em partida. Versões diferentes do compilador ou do SPIRV-Tools podem produzir arquivos diferentes.

## Estrutura do repositório

| Diretório | Conteúdo |
| --- | --- |
| [Menu](Menu/) | Código do F7, compilação, inicializador para Wine e cópias de progresso |
| [Menu/tests](Menu/tests/) | Testes de integração, cópias de segurança e inicializações simuladas |
| [Graphics](Graphics/) | Ajustes dos shaders e gerador de perfis gráficos |
| [Compat](Compat/) | Correção independente de compatibilidade da beta 1.2.1 |
| [docs](docs/) | Guias em inglês e português do Brasil |

Os comandos principais são `install.py` e `test.sh`. Os atalhos `instalar.py` e `testar.sh` continuam disponíveis. Os nomes dos arquivos instalados foram preservados para manter a compatibilidade com os atalhos e as cópias de segurança existentes.

## O que pode entrar no Git

Mantenha apenas os fontes e a documentação do projeto. O instalador obtém os módulos gráficos da cópia local durante a execução. Os executáveis gerados também contêm partes do jogo e devem ficar fora do repositório. Ao relatar um problema, remova caminhos pessoais, identificadores e dados de partida dos trechos de diagnóstico.
