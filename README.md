<h1>ECOS DA FAZENDA MENDES<h1>

# Esse é o trabalho de N2 para materia de Tecnicas de Programação 

# Linguagem e compilador
liguagem C pura
verção do gcc 4.9.2

### Para jogar encontre a localização da pasta do jogo com:

## No Windows

 Get-ChildItem -Path "$env:USERPROFILE" -Filter "ECOS-DA-FAZENDA-MENDES-jogo.c" -Recurse -ErrorAction SilentlyContinue | Select-Object -ExpandProperty DirectoryName

 ### Depois copie e cole o que a localização

 CD "SUA LOCALIZAÇÂO AQUI"

 ### Depois

 gcc ECOS-DA-FAZENDA-MENDES-jogo.c -o jogo.exe; .\jogo.exe

 ### Manual do jogo

 1. Início e comandos básicos
Digite 1 e pressione ENTER para começar.

Avance pelo prólogo e pela carta de Jailson pressionando ENTER.

Use os comandos gerais a qualquer momento (o jogo converte tudo para maiúsculas):

OLHAR ou VER: mostra o ambiente atual, a arte ASCII, a descrição e as saídas.

INVENTARIO: lista os itens coletados.

USAR CURA: cura +10 de vida (até o limite de 80) se você tiver o Equipamento Médico e ainda não o tiver usado.

DICA: exibe comandos sugeridos para a sala onde você está.

AJUDA: lista os comandos disponíveis.

SALVAR / CARREGAR: grava ou lê o progresso em save.txt.

ENCONTRAR [AMBIENTE]: busca um caminho até o ambiente informado (ex.: ENCONTRAR COZINHA).

2. Quintal (Ambiente 0)
Seu objetivo aqui é pegar a Chave Principal e abrir a porta da casa.

VER CAIXA: coleta a Chave Principal (itens[0]).

IR ARVORE: avisa sobre a árvore; na primeira vez, um galho cai e tira 10 de vida.

IR CASA: informa que a porta principal está trancada.

IR PORTA: com a Chave Principal no inventário, abre a porta e leva você para a Sala principal (Ambiente 1).

3. Sala Principal (Ambiente 1)
Aqui você pega a Chave Enferrujada e enfrenta o primeiro momento de tensão com Augusto.

IR ARMARIO ou VER ARMARIO: coleta a Chave Enferrujada (itens[1]).

VER RETRATO: lê a anotação atrás do retrato da família Mendes.

IR COMODA e IR MESA: examinam os objetos da sala.

VER MANCHAS:

Pergunta se você quer tocar (1 para SIM, 2 para NÃO). Tocar tira 10 de vida.

Augusto aparece e você tem 20 segundos para se esconder digitando IR ARMARIO ou IR MESA e apertando ENTER antes que o tempo acabe.

Saídas: IR COZINHA (Ambiente 2) ou IR CORREDOR (Ambiente 3).

4. Cozinha (Ambiente 2)
Ótima parada para pegar cura e investigar pistas.

IR GELADEIRA ou VER GELADEIRA: coleta o Equipamento Médico (itens[2]).

VER PIA, VER MESA, VER ARMARIO, VER FOGAO: revelam detalhes e o bilhete sobre Augusto.

Saídas: IR SALA (Ambiente 1) ou IR CORREDOR (Ambiente 3).

5. Corredor (Ambiente 3)
Funciona como hub para três áreas:

IR BANHEIRO (Ambiente 5)

IR BIBLIOTECA (Ambiente 4)

IR QUARTO (Ambiente 6) — só abre depois que o enigma 0 (o cofre da biblioteca) for resolvido.

IR SALA (Ambiente 1)

6. Banheiro (Ambiente 5)
VER ESPELHO e VER PIA: investigam o local.

VER DUTO ou OLHAR DUTO: na primeira vez, um rato salta e causa 50 de dano (cuidado com a sua vida antes de olhar!).

IR CORREDOR: volta para o corredor.

7. Biblioteca (Ambiente 4)
Aqui você desbloqueia o acesso ao quarto e pega o cartão do laboratório.

VER MESA: libera a leitura dos documentos.

LER DOCUMENTOS: mostra as pistas do Projeto M-13 (início em 2023, mês 07).

VER ESTANTE: revela o cofre escondido atrás dos livros.

ABRIR COFRE: inicia o timer de 60 segundos. Digite a senha 2307 e pressione ENTER.

Ao acertar, você recebe o Cartão de acesso (itens[3]) e libera LER RELATORIO e LER DOCUMENTO.

IR CORREDOR: retorna ao corredor.

8. Quarto do Augusto (Ambiente 6)
Aqui você abre a passagem secreta, encontra Jailson e segue para o laboratório.

VER CRIADO: encontra o diário de Augusto.

LER DIARIO: lê o registro sobre Jailson e a data de 23 de julho de 2024.

VER CALENDARIO: mostra JULHO DE 2024 com o dia 23 marcado.

ABRIR ARMARIO ou VER ARMARIO: após ler o diário e ver o calendário, inicia o timer de 180 segundos. Digite 2307 e pressione ENTER para abrir a passagem secreta.

IR PASSAGEM: entra na passagem até a cela. Se você tiver a Chave Enferrujada (itens[1]), abre a cela, fala com Jailson e vai direto para o Laboratório (Ambiente 7).

IR CORREDOR: volta ao corredor.

9. Laboratório (Ambiente 7) e Final
Para desativar o sistema de contenção e escapar:

Investigue o laboratório com:

VER BANCADA

VER RECIPIENTES

LER REGISTROS

VER MONITOR

VER TERMINAL

USAR CARTAO: insere o Cartão de acesso no terminal.

Certifique-se de que os enigmas anteriores estejam resolvidos e que as áreas anteriores tenham sido visitadas (ambientes[0..6].visitado).

ATIVAR EMERGENCIA: inicia o timer de 180 segundos. Digite a sequência 230713 e pressione ENTER para desativar a contenção, fugir com Jailson e concluir o jogo (localAtual = 8).