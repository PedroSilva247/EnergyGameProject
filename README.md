# EnergyGame

## Integrantes

- Davi Lima Ramos 00618829
- Pedro Silveira da Silva 00618833

## Interface e compilação

Interface gráfica, com a Raylib V6.2

Código de compilação (Linux e WSL):

```bash
gcc -std=c11 -Wall -Wextra -o jogo */**/*.c -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
```

## Como Executar

```bash
./jogo
```

## Tamanho Mínimo de Janela

400 pixels de largura e 300 pixels de altura

## Comandos

### Em tela inicial:
- Mouse para selecionar os botões
- ESC para fechar o jogo

### Em tela de menu:
- Mouse para selecionar os botões
- ESC para voltar à tela inicial

### Em tela de gameplay:
- W para movimentar o boneco para cima
- A para a esquerda
- D para a direita
- S para baixo
- ESC para abrir e fechar o menu de pause
- R para jogar novamente
- G para desistir

## Leitura do mapa

O programa lê todos os mapas presentes na pasta /resources/levels com nomes "levelN.tex" sendo N sempre começando em 1 e somando 1 a cada level. Os arquivos .txt devem seguir o modelo presente na pasta levels.

## Efeitos dos Eventos

### Aleatórios

- Cegueira: limita a visibilidade do player
- Invisibilidade: torna o player invisível
- Escudo: deixa o player invulnerável à próxima armadilha em que ele cair, perdendo o efeito de escudo após isso.

## Legenda do mapa

- Cogumelo: recupera N energias e tira os efeitos negativos (sendo N um inteiro configurado em config.c, atualmente é igual a 5)
- Armadilha: tira N energias e tira os efeitos positivos (sendo N um inteiro configurado em config.c, atualmente é igual a 2)
- Árvore: parede
- Interrogação: evento aleatório
- Diamante: cristal
- Portal (fechado ou aberto): saída (fechada ou aberta)

## Divisão de Responsabilidades

| Integrante | Responsabilidades |
| --- | --- |
| Davi Lima | Parte artística e aplicação dela no código |
| Pedro Silveira | Responsividade, criação das structs, a base lógica do jogo e seu funcionamento |

## Extensões

- Visual do jogo
- Efeitos do jogador
- Tela inicial
- Tela de níveis
- Menu de pause
- Sprite do player varia conforme sua direção e efeitos
- Música e efeitos sonoros presentes
- Base do código que permite adicionar cada vez mais funcionalidades
- Diferentes níveis com variadas dificuldades
- Menus clicáveis
- Responsividade

## Limitações

- Os mapas devem ser quadrados
- O mapa não deve ser muito grande, pois os tiles ficam pequenos, tirando a definição
- A tela de níveis não é totalmente adaptada para muitos níveis (não desenha os que não cabem no painel)
- Faltam configurações para alterar os comandos e volumes de sons e músicas
- Não possui sistema de pontuação 
- Não guarda o histórico do player (todas as fases liberadas)
- Para a criação de novos efeitos que alteram o visual do retrato do player, a criação de novas imagens cresce exponencialmente

## Caminho do level 3

U (cima), R (direita), L (esquerda), D (baixo):

```
D2 R2 D2 R2 U2 R2 U2 R4 D2 L2 D4 L8 D4 U6 D2 R6 D4 R2 U2 R2 D2 U6
```

Com 61 de energia restante e 70 turnos (Se não pegar o shield no primeiro evento aleatório, caso contrário, encerrará com 64 de energia).

## Testes

| Teste | Resultado |
| --- | --- |
| Carregamento do mapa | Mapa do arquivo aparece corretamente na tela. |
| Arquivo ausente e/ou malformado | O level não é carregado e aparece uma mensagem no terminal, mas não encerra o programa. |
| Movimento bloqueado | Posição, energia e turnos não mudam; mensagem aparece. |
| Sair dos Limites | Posição, energia e turnos não mudam. |
| Coleta | Cristais aumentam, casa vira ‘e’. |
| Evento Positivo | Energia aumenta em 5 (caso atinja o máximo de energia previsto, ele aumenta o limite de energia), retira os efeitos negativos. |
| Evento Negativo | Retira 3 de energia (sem ficar negativa) e os efeitos positivos. |
| Evento Consumido (voltar para uma casa cujo evento já havia sido consumido) | Nada acontece. |
| Saída sem requisito | Nada acontece. |
| Vitória | Tela de vitória com jogar novamente ou ir para o próximo nível (caso não exista, volta para o menu). |
| Derrota | Tela de derrota com jogar novamente ou ir para o próximo nível (caso não exista, volta para o menu). |
| Desistência | Tela de desistência com jogar novamente ou ir para o próximo nível (caso não exista, volta para o menu). |
| Jogar Novamente | Nova partida com mapa, energia, cristais, turnos e posição reiniciados. |
| Voltar | Retorna para o menu do jogo. |
| Sair | Fecha o jogo. |
