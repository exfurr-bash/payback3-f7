# Payback 3 • Menu F7

[English](menu.md) · **Português (Brasil)**

O F7 começa em inglês. Em uma partida local, acesse **F7 → Language / Idioma → Português (Brasil)**. A escolha fica em `PB3-F7.ini` e vale para todos os perfis. O inicializador lê essa preferência na próxima abertura.

Abra **Jogar com mod.sh**, **Jogar com gráficos.sh**, **Jogar Realista.sh** ou **Jogar Realista+.sh** na pasta da edição desejada. Todas as opções abaixo valem para os quatro inicializadores. As betas 1.3 e 1.4 já incluem a correção de salvamento. O F7 aplica a correção de `open_memstream` somente na beta 1.2.1.

## Controle na beta 1.4

Os cinco executáveis do F7 usam automaticamente o primeiro controle XInput conectado. Controles compatíveis com Xbox 360 funcionam pelo Wine. Comece com os analógicos centralizados e os gatilhos soltos. É possível alternar entre controle, teclado e mouse durante a partida. Se o controle desconectar ou o jogo perder o foco, o F7 solta os comandos do controle. Deixe os analógicos voltarem ao centro e solte os botões e gatilhos antes de continuar.

Toque em **Back / View** para abrir o F7. Entre em **Controle** para conferir a conexão, escolher a sensibilidade da câmera, inverter o eixo vertical ou restaurar os ajustes. Para usar combinações, segure Back antes de pressionar o segundo botão.

| Comando | A pé | No veículo |
| --- | --- | --- |
| Analógico esquerdo | Mover em qualquer direção. Incline pouco para andar devagar. | Virar. Em aeronaves, empurre para cima ou para baixo para subir ou descer. |
| Analógico direito | Olhar ao redor | Girar a câmera ao redor do veículo |
| LT / RT | Mirar / disparar | Frear ou dar ré / acelerar. Segure os dois para fazer burnout. |
| LB / RB | Arma anterior / próxima | Mirar / disparar |
| A | Pular | Freio de mão ou derrapagem |
| B | Entrar como passageiro | Ação especial do veículo |
| X / Y | Interagir / entrar | Interagir / sair ou reaparecer na corrida |
| Clique no analógico esquerdo | Correr | Turbo, se ativado no F7 |
| Clique no analógico direito | Ação especial | Centralizar a câmera na partida local |
| Direcional esquerdo / direito | Arma anterior / próxima | Arma anterior / próxima |
| Direcional para cima / baixo | Recrutar / dispensar | Buzinar / trocar de assento |
| Start / Menu | Pausar | Pausar |

**Menus e mapa.** Navegue pelo direcional ou analógico esquerdo, confirme com A e volte com B. No F7, direita e esquerda abrem e fecham submenus. Nos menus do jogo, mova o ponteiro com o analógico direito e clique com RT ou X. No mapa, segure RT para arrastar, use LB / RB para afastar ou aproximar, LT para apagar a rota e Y para inspecionar um ponto. **Back + Start** alterna o cursor livre do porte. Nesse modo, A clica e X confirma. Repita a combinação para voltar a controlar a câmera.

**Comandos extras.** Segure Back e pressione LB para ir à próxima estação, RB para a próxima música, clique no analógico esquerdo para ligar ou desligar o rádio ou no direito para o modo Vigilante. Back + LT troca de assento e Back + RT usa a ação especial. Back + direcional para cima, direita, baixo e esquerda aciona os comandos 3 a 6. Back + A, B, X e Y aciona os comandos 7, 8, 9 e 0. As opções disponíveis dependem do veículo.

**Ajuste fino.** Para personalizar os valores abaixo, feche o jogo e edite a seção `[Gamepad]` do `PB3-F7.ini`. Preserve as outras seções. A sensibilidade e a inversão escolhidas no F7 ficam nesse mesmo arquivo. As zonas mortas aceitam valores de 0 a 30000. Aumente o valor se o analógico se mover sozinho. O limiar dos gatilhos aceita 0 a 240. As duas velocidades aceitam 50 a 5000. Use `Enabled=0` para desligar a integração na próxima abertura.

```ini
[Gamepad]
Enabled=1
LeftDeadzone=7849
RightDeadzone=8689
TriggerThreshold=30
LookSpeed=960
CursorSpeed=1050
InvertY=0
```

Para o diagnóstico, rode `./"Jogar com mod.sh" --debug` na pasta do jogo e procure `[PB3] XInput`. Se cada toque gerar duas ações, desative outros mapeamentos de controle para teclado nesse jogo. Os avisos na tela ainda mostram as teclas do porte para PC. Para digitar texto, use o teclado.

## Câmera do jogo nas betas 1.3 e 1.4

Pause a partida, selecione **Photo** e clique no ícone da câmera. Todos os perfis do F7 salvam um PNG na pasta `Photos` ao lado do executável. O nome de cada arquivo usa a data e hora UTC. O botão de compartilhar também cria uma cópia local. Nenhuma foto é enviada.

A imagem vem da câmera do jogo e mantém o ajuste de exposição. A saída é RGB de 8 bits por canal. O HDR é convertido para SDR. Se faltar espaço ou permissão de gravação, confira a mensagem no terminal, corrija o problema e tente de novo sem reiniciar o jogo.

## Primeiros passos

Abra **F7** durante uma partida local. Use o mouse ou as setas e Enter. Esc fecha o menu. A primeira linha mostra quem você controla, os pontos de vida ou resistência, a hora do céu e os FPS estimados. A linha seguinte mostra o estado da última ação ou uma dica de uso. As leituras são atualizadas ao abrir o menu.

| Teclas iniciais | Ação |
|---|---|
| F7 | Abre o menu |
| Ctrl + F8 | Socorro. Cura a pé ou repara o veículo. Também cura o motorista quando o jogo confirma o vínculo com o personagem conhecido. |
| Ctrl + F9 | Freia o veículo no plano horizontal |
| Shift + F7 | Alterna o clima |
| Ctrl + F7 | Restaura o clima e o ciclo do céu |

A opção **Atalhos e preferências → Manter F7 aberto após cada ação** permite fazer vários ajustes seguidos. Use Esc para sair. O comando **Desativar todos os mods** encerra os efeitos do menu e os pedidos pendentes. O jogo pode continuar executando um evento que já começou, como o tornado.

## Atalhos e preferências

Em **Atalhos e preferências**, escolha uma das oito combinações Ctrl + F1 a F5, F8, F9 ou F12. Abra F7 de novo, se necessário. A próxima seleção atribui a ação à tecla sem executá-la. O cabeçalho mostra qual tecla está sendo configurada. Escolha **Remover este atalho** para liberá-la ou **Cancelar associação** para desistir. Uma tecla sem vínculo continua disponível para o jogo. As ações imediatas exigem controle local e o tipo de personagem adequado quando forem executadas.

As opções permanentes, o clima e horário manuais e os atalhos ficam em **PB3-F7.ini**, na pasta da edição. A configuração é compartilhada entre os perfis gráficos dessa instalação. Eventos temporários, alvos de escolta, comandos pendentes e reservas memorizadas só valem na sessão. O diagnóstico de inicialização com `--debug` prevalece ao abrir o jogo.

Cada categoria tem um comando de restauração. Restaurar jogador ou veículo também desliga a proteção conjunta, pois ela atende às duas categorias. Para voltar ao padrão de fábrica, feche o jogo e renomeie **PB3-F7.ini**. Em uma configuração nova, **Moedas infinitas** começa ativada.

## Jogador e armas

- **God mode a pé e no veículo** acompanha a troca de controle. É uma alternativa aos modos separados de vida, regeneração e blindagem. Escolher um dos modos separados cancela a proteção conjunta. Não há garantia contra mortes por roteiro ou limites do mapa.
- **Proteção contra impactos** bloqueia caminhos de colisão identificados a pé, sem bloquear os tiros. Quedas ou atropelamentos que usem outro caminho ainda podem causar dano.
- **Jogador** oferece cura imediata, vida cheia, regeneração, God mode a pé e velocidades normal, 1,5× ou 2×. O jogo ainda aplica animações e física.
- **Equipar uma arma** mostra o código da arma em uso e as onze reservas por código e capacidade. Escolha uma para completar e equipar somente aquela. Os nomes oficiais não foram confirmados. Certos modelos com animação especial exigem trocar de arma manualmente. A missão pode restringir a seleção.
- **Armas e munição** mantém as opções de dar todas as armas, repor reservas não vazias, manter munição, remover o intervalo de disparo e hitkill local. O hitkill atua nos projéteis reconhecidos.
- **Munição contínua** repõe as reservas em uso e limpa os dois tempos negativos de espera conhecidos. Algumas animações e a exigência de apertar novamente o botão podem continuar.
- **Recuperar armas ao renascer** guarda as reservas a pé na memória. Quando o mod observa a vida chegar a zero, repõe o que foi perdido no retorno do jogador local em até 45 segundos. Preserva quantidades maiores recebidas nesse intervalo. Se o jogo retirar o controle antes de comunicar a morte, a recuperação pode não ocorrer.

## Veículo

Na beta 1.4, segure **Espaço** enquanto faz uma curva de carro para derrapar. O freio de mão tem uma tecla própria em **Controls → Driving**. Segure **W + S** para fazer os pneus patinarem e solte **S** para acelerar. O freio do F7 continua zerando o movimento horizontal uma vez.

- **Centralizar câmera do veículo** está disponível em partidas locais nas betas 1.3 e 1.4. Depois que você olha ao redor, a câmera mantém o ângulo escolhido em relação ao veículo nas curvas. A mira continua independente. A câmera não volta mais sozinha após três segundos. Para retomar o acompanhamento normal, use **F7 → Veículo → Centralizar câmera do veículo** ou atribua um atalho em **Atalhos e preferências**.
- **Reparar ao entrar** restaura a resistência uma vez por troca de veículo. Reparar agora, recuperação gradual, resistência cheia e God mode do veículo continuam disponíveis. A aparência dos danos pode permanecer.
- Escolha **Aceleração 1,5×, 2× ou 3×** e acelere com W ou seta para cima. O mod amplifica o ganho de velocidade medido entre passos da simulação, com limite por passo e de velocidade. Ele não multiplica a velocidade final. S ou seta para baixo suspendem o ganho extra.
- **Supervelocidade** funciona segurando Shift com o veículo em movimento. A opção é alternativa aos multiplicadores. A velocidade vertical é preservada. Selecione **Aceleração original** para desativar os dois modos.
- **Frear agora** zera o movimento horizontal uma vez. O movimento pode recomeçar se você continuar acelerando.
- **Tentar desvirar o veículo** aplica um impulso e gira o veículo pela física durante até dois segundos, sem escrever nas coordenadas. Use quase parado e com espaço livre. É experimental. Se estiver preso, a rotação pode não completar.

## Escolta manual

Aproxime-se de quem deseja proteger e abra **Escolta**. Marque a pessoa mais próxima ou o veículo atual. A pé, a opção de veículo escolhe o mais próximo. Os limites de busca são 12 e 18 unidades do mundo, respectivamente. A seleção usa proximidade e pode incluir um adversário. Não há classificação automática de aliado ou objetivo.

Você pode marcar até seis alvos. O mod bloqueia danos conhecidos e recupera a resistência observada enquanto a entrada na tabela do jogo continuar válida. Um objeto morto não é ressuscitado. **Encerrar todas as escoltas** limpa as marcações. Faça isso antes de uma missão que exija destruir um veículo protegido.

## Clima, horário e eventos

Em **Clima**, escolha automático, céu limpo, nublado, garoa, chuva, tempestade, neblina ou poucas nuvens. **Iniciar tornado** faz uma tentativa de ativar o evento nativo. O motor escolhe o terreno e a trajetória. Se não houver terreno válido, experimente outra área.

**Horário do céu** oferece seis horários, fixação em blocos de 15 minutos e ajustes de 15 minutos ou 1 hora. É independente do cronômetro da missão. Em **Eventos temporários**, escolha entre seis sequências. O tempo continua correndo em pausa. Ao terminar, o evento restaura as opções manuais. Alterar o clima ou o horário encerra o evento temporário.

## Moedas, progresso e reversão

**Moedas infinitas** usa o modo ilimitado do próprio jogo em partidas locais. O jogo controla a exibição das moedas, a verificação dos preços e os gastos. As pausas programadas para anúncios ficam suspensas enquanto a opção está ativa. A pausa manual e os avisos das missões continuam disponíveis.

Desmarque a opção para voltar ao saldo e ao temporizador do perfil. O F7 guarda a escolha em `PB3-F7.ini`, na chave `SaldoReal` (0 para ilimitado, 1 para usar a configuração do perfil). A opção de moedas ilimitadas do arquivo de progresso permanece intacta. Em salas online, o F7 suspende o efeito. Os preços em dinheiro continuam usando o dinheiro da campanha.

Os inicializadores Linux chamam **salvar.py** com Python 3 antes de abrir o Wine. O histórico privado em **Backups F7** contém os cinco últimos estados distintos de `game-data/Payback.ini` e dos arquivos `.sav` presentes na raiz de `game-data`. As cópias são feitas antes de cada partida, e abrir um EXE diretamente pula essa etapa. Uma falha de backup gera aviso no terminal. Para restaurar, feche o jogo, guarde o progresso atual à parte e extraia a cópia desejada na pasta da mesma edição.

Para jogar sem o menu, abra **Payback 3.exe**. O progresso é compartilhado entre os executáveis da mesma instalação. Itens adquiridos em uma partida podem continuar salvos mesmo após desativar **Moedas infinitas**. Guarde suas cópias de progresso em local privado.

## Diagnóstico

Abra um dos comandos abaixo na pasta da versão desejada.

```bash
./"Jogar com mod.sh" --debug
./"Jogar com gráficos.sh" --qualidade --debug
./"Jogar Realista.sh" --debug
./"Jogar Realista+.sh" --debug
```

Procure as linhas `[PB3]` em **PB3-Menu.log**, **PB3-Graficos.log**, **PB3-Realista.log** ou **PB3-Realista+.log**. Em **Diagnóstico**, mostre o estado no terminal ou ative o relatório a cada três segundos. O menu apresenta contadores de intervenções do mod. Eles não comprovam o efeito final após a física ou o roteiro.

- `moedas=infinitas-nativas` indica que o F7 solicitou o modo ilimitado. `moedas=normais` usa a configuração do perfil.
- `turbo_shift` conta os passos com Shift reconhecido. `impulsos` e `aceleracoes` contam mudanças aplicadas. Em `motor`, 0 indica inatividade, 1 aguarda a tecla, 2 aguarda ganho de velocidade, 3 indica impulso, 4 indica limite e 5 indica pausa longa.
- `freios`, `desvirados`, `reparos`, `inventarios` e `escolta` registram o resultado das ações. `sem_alvo` indica tentativas sem candidato. `gravacao_falhou=1` indica falha ao salvar preferências.
- `bloqueios`, `explosoes_bloqueadas`, `acertos`, `recargas` e `passos` registram as intervenções no combate e na movimentação.

Consulte as [instruções de instalação e testes](../README.pt-BR.md).
