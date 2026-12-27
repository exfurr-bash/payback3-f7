# Payback 3 com gráficos ajustados

[English](graphics.md) · **Português (Brasil)**

Para usar o perfil **Realista**, abra **Jogar Realista.sh** na pasta da versão desejada. **Jogar com gráficos.sh** continua abrindo o **Equilibrado** por padrão. O menu **F7** continua disponível na partida. A troca de perfil exige fechar e abrir o jogo, pois o porte carrega os shaders ao iniciar.

| Perfil | Filtragem anisotrópica solicitada | Amostras extras nas sombras ESM | Redução de ruído |
| --- | --- | --- | --- |
| Equilibrado | 8× | 2 | Moderada |
| Qualidade | 16× | 4 | Mais intensa |
| Realista | 8× | 2 | Moderada |
| Realista+ | 8× | 4 | Moderada |

O limite real de filtragem depende da GPU, dos materiais e das opções de compatibilidade do porte. Os perfis preservam as opções de filtragem reduzida e desativada.

## Gráficos na beta 1.4

O gerador identifica 59 shaders e ajusta 26 por perfil. Ele preserva os seis shaders de nuvens, a mistura de materiais do terreno e as verificações de exposição do porte. O filtro temporal mantém as verificações da 1.4 para cores inválidas e amostras fora dos limites do quadro anterior.

## Resolução manual nas betas 1.3 e 1.4

Em qualquer perfil F7, abra **Options → Graphics**, coloque **Automatic** em **No** e **DRS** em **Off** e ajuste **Resolution (%)**. Valores de 25% a 99% fixam a escala da cena nos dois modos do F10. Com 75%, uma janela de 1280 × 720 renderiza a cena 3D em 960 × 540. A janela e a interface mantêm o tamanho original.

Volte o controle para **100%** para que o **F10** volte a alternar entre escala nativa e adaptativa. Com o DRS ligado, o modo nativo segue a escala solicitada pelo jogo e o adaptativo usa o tempo disponível para renderizar cada quadro no PC. Confira a porcentagem aplicada em `scene=` nas amostras de desempenho do arquivo `Payback3.log`.

## Perfil Realista

O perfil suaviza o brilho intenso de faróis e do céu na saída SDR, ajusta a saturação conforme a luminosidade e dá mais profundidade à atmosfera. O reflexo da luz direta varia com o ângulo da câmera e a rugosidade do material. O TAA e a suavização de sombras usam a configuração do Equilibrado.

A resolução adaptativa do porte começa com alvo de **30 FPS** e escala de **70% a 100%** por eixo. Em 1920 × 1080, o limite inferior corresponde a cerca de 1344 × 756 para a cena. O jogo pode ajustar a resolução para alinhar as dimensões. A escala reduz a carga de renderização quando necessário. O alvo não garante um mínimo de 8 FPS, especialmente em carregamentos ou pausas da CPU.

**F10** alterna entre a resolução adaptativa e a nativa. Opções salvas em `game-data/pc-controls.ini` e a variável de ambiente `PB3_NATIVE_SCALE` podem prevalecer sobre o padrão. No log da beta, `native=0` indica resolução adaptativa. O instalador não modifica o arquivo de controles.

Ao fechar o jogo, o inicializador mostra o resumo de desempenho se a versão tiver gerado as linhas de FPS no arquivo `Payback3.log`. Uma média de 120 quadros pode esconder travadas. Por isso o resumo também conta blocos com algum quadro acima de 125 ms, incluindo carregamentos. Use `--debug` para guardar a saída em **PB3-Realista.log**. O log anterior passa a **PB3-Realista-anterior.log**.

## Realista+

Abra **Jogar Realista+.sh** para testar a iluminação com mais amostras. O perfil aproveita os mapas de profundidade e cor do ambiente que o jogo já calcula. A etapa de luz indireta traça três raios por ponto sombreado, em vez de dois. O shader calcula a média de cada contribuição separadamente para reduzir o ruído sem aumentar a exposição. O número de rebotes não muda. O método depende do que os mapas mostram e não oferece path tracing completo da cena.

Em superfícies lisas vistas de lado, parte da luz difusa passa para o reflexo. Quando o jogo usa o traçado de maior precisão, o perfil refina a posição do reflexo em até uma etapa adicional, mantendo o limite de seis. A suavização das sombras ESM usa quatro amostras extras ao redor da amostra central.

O Realista+ usa a mesma resolução adaptativa e o mesmo filtro temporal do Realista. As amostras extras podem reduzir os FPS ou fazer o jogo baixar a resolução interna. Compare os dois no mesmo local, horário e clima. Use `--debug` para registrar a execução em `PB3-Realista+.log`. Para voltar, feche o jogo e abra **Jogar Realista.sh**.

## Como iniciar pelo terminal

Execute um destes comandos na pasta do jogo.

```bash
./"Jogar Realista.sh"
./"Jogar Realista.sh" --debug
./"Jogar Realista+.sh" --debug
./"Jogar com gráficos.sh"
./"Jogar com gráficos.sh" --qualidade
./"Jogar com gráficos.sh" --debug
./"Jogar com gráficos.sh" --qualidade --debug
```

Nos perfis Equilibrado e Qualidade, o diagnóstico aparece no terminal e em **PB3-Graficos.log**. O último log de diagnóstico fica em **PB3-Graficos-anterior.log**. Procure por `anisotropy override` para conferir o limite escolhido pelo porte. A linha `PC shader: native_taa.spv` indica que o módulo foi carregado. O efeito depende de o TAA estar ativo na partida.

Para voltar ao visual anterior com F7, abra **Jogar com mod.sh**. Os perfis da mesma versão compartilham os saves. Trocar de inicializador preserva o progresso.

## O que mudou

- Com o TAA ligado, o filtro espacial usa os quatro pixels vizinhos e dá menos peso a cores diferentes. O filtro temporal aproveita o histórico do jogo e responde mais rápido a diferenças grandes. A rejeição de histórico do porte permanece ativa.
- A iluminação indireta usa menos granulação de quantização. Parte do ruído foi mantida para reduzir o risco de faixas em degradês.
- A nitidez depende do contraste local. A saída SDR recebe uma curva de contraste leve e um pequeno aumento de saturação. A variante de cor estendida EDR permanece original.
- As sombras direcionais ESM recebem suavização. O ajuste de reflexos usa mais detalhe no mapa de ambiente de superfícies lisas. A distância de renderização permanece original.

## Comparação em partida

O gerador valida 26 módulos SPIR-V por perfil para Vulkan 1.1. O teste estrutural não mede o desempenho da sua GPU. Para comparar os perfis, mantenha o local, o horário, o clima e a resolução. Observe os contornos dos carros em movimento, as sombras no asfalto e os reflexos. Reabra o F7 para atualizar a estimativa de FPS. Se aparecerem rastros ou houver perda de desempenho, teste o Equilibrado ou o menu sem alterações gráficas.

Para conferir se os arquivos instalados correspondem a uma nova compilação, consulte as [instruções de verificação](../README.pt-BR.md).
