#include <stdio.h>
#include <string.h>
#include <time.h> //Pra fazer timer
#include <conio.h>//será utilizada para permitir que o jogador digite durante o timer sem que o programa fique parado esperando o Enter.
#include <stdbool.h> //Permite deixar True ou False
#include <ctype.h> //usei para converter as letras minusculas em maiusculas

//                            banheiro[5]
//                                |
//Entrada[0] ___ salão[1] ___corredor[3] __________Quarto[6]_____Laboratório[7]
//                   |               |
//              cozinha[2]    biblioteca[4]  

struct Player {
    char nome[50]; //Robson
    int vida; //80
    int localAtual;
    int inventario[10];
    int qtd_itens; //Inicia com 0
};
 
struct Item {
    int id;
    char nome[50];
    char descricao[100];
    bool coletado, utilizado;
};
 
struct Ambiente {
    int id; //8 locais
    char nome[50];
    char descricao[500];
    char arteASCII[800];
    int saidas[4]; //Norte, Sul, Leste, Oeste
    bool visitado, bloqueado; //Os 7 ambientes tem que ser visitados para liberar o enigma do ultimo
};
 
struct Enigma {
    int id;
    char descricao[100];
    char resposta[100];
    bool resolvido;
};

void Ajuda(void);
void Dica(struct Player jogador);
void usarCura(struct Player *jogador, struct Item itens[]);
void mostrarSaidas(int localAtual, struct Ambiente ambientes[]);
void mostrarAmbiente(int localAtual, struct Ambiente ambientes[]);
void mostrarInventario(struct Player *jogador, struct Item itens[]);
int salvarJogo(char *caminho, struct Player jogador, struct Enigma enigmas[]);
int carregarJogo(char *caminho, struct Player *jogador, struct Enigma enigmas[]);
int encontrarAmbiente(struct Ambiente *ambientes, int localAtual, int localAlvo, int *visitado);
void RealizarAcao(struct Player *jogador, struct Ambiente *Ambientes, struct Item itens[], struct Enigma enigmas[], char *comando, size_t tamanho);
void jogarQuintal(struct Player *jogador, struct Ambiente *ambientes, struct Item *itens, struct Enigma enigmas[]);
void jogarSala(struct Player *jogador, struct Ambiente *ambientes, struct Item *itens, struct Enigma enigmas[]);
void jogarCozinha(struct Player *jogador, struct Ambiente *ambientes, struct Item *itens, struct Enigma enigmas[]);
void jogarCorredor(struct Player *jogador, struct Ambiente *ambientes, struct Item *itens, struct Enigma enigmas[]);
void jogarBiblioteca(struct Player *jogador, struct Ambiente *ambientes, struct Item *itens, struct Enigma enigmas[]);
void jogarBanheiro(struct Player *jogador, struct Ambiente *ambientes, struct Item *itens, struct Enigma enigmas[]);
void jogarQuarto(struct Player *jogador, struct Ambiente *ambientes, struct Item *itens, struct Enigma enigmas[]);
void jogarLaboratorio(struct Player *jogador, struct Ambiente *ambientes, struct Item *itens, struct Enigma enigmas[]);

void Ajuda(void) {
    printf("\n==================== AJUDA / COMANDOS ====================\n");
    printf("Comandos gerais:\n");
    printf("  VER / OLHAR          - Mostra o ambiente atual, arte e saidas\n");
    printf("  INVENTARIO           - Lista os itens coletados\n");
    printf("  USAR CURA            - Usa um item de cura se disponivel\n");
    printf("  DICA                 - Mostra sugestoes de comandos para a sala atual\n");
    printf("  AJUDA                - Exibe esta lista de comandos\n");
    printf("  SALVAR               - Salva o progresso em save.txt\n");
    printf("  CARREGAR             - Carrega o progresso de save.txt\n");
    printf("  ENCONTRAR [AMBIENTE] - Busca um caminho ate o ambiente informado\n");
    printf("\nComandos de exploracao e interacao:\n");
    printf("  IR [ALVO]            - Move-se para um local ou objeto (ex: IR PORTA)\n");
    printf("  VER [ALVO]           - Examina um objeto ou local (ex: VER CAIXA)\n");
    printf("  LER [DOCUMENTO]      - Le documentos, diarios ou relatorios encontrados\n");
    printf("  ABRIR COFRE / ARMARIO - Tenta abrir cofres ou compartimentos\n");
    printf("============================================================\n");
}

int encontrarAmbiente(struct Ambiente *ambientes, int localAtual, int localAlvo, int *visitado){
    visitado[localAtual] = 1;
    printf("Explorando: %d\n", localAtual);
    if(localAtual == localAlvo){
        printf("Sala %d encontrada", localAlvo);
        return 1;
    }
    int i;
    for(i = 0; i < 4; i++){
        int proximaSala = ambientes[localAtual].saidas[i];
    
        if(proximaSala != -1 && !visitado[proximaSala] && !ambientes[proximaSala].bloqueado){
            if (encontrarAmbiente(ambientes, proximaSala, localAlvo, visitado)) {
                    return 1; 
            }
        }
    }

    return 0;
}

void mostrarInventario(struct Player *jogador, struct Item itens[]){
    int i;

    printf("==============Inventario=============\n");

    if(jogador->qtd_itens == 0){
        printf("Seu inventário esta vazio\n");
        return;
    }
    for(i = 0; i < jogador->qtd_itens; i++){
        int idItem = jogador->inventario[i];
        printf("Item [%d]: %s\n", i, itens[idItem].nome);
        printf("Descricao: %s\n", itens[idItem].descricao);
    }
}

void mostrarSaidas(int localAtual, struct Ambiente ambientes[]) {
    int i;
    int encontrouSaida = 0;

    printf("\nPossiveis caminhos/ambientes conectados:\n");

    for (i = 0; i < 8; i++) {
        if (localAtual == ambientes[i].id) {
            int s;
            for (s = 0; s < 4; s++) {
                int destinoId = ambientes[i].saidas[s];
                if (destinoId != -1) {
                    int j;
                    for (j = 0; j < 8; j++) {
                        if (ambientes[j].id == destinoId) {
                            if (ambientes[j].bloqueado) {
                                printf("- %s (bloqueado)\n", ambientes[j].nome);
                            } else {
                                printf("- %s\n", ambientes[j].nome);
                            }
                            encontrouSaida = 1;
                            break;
                        }
                    }
                }
            }
            break;
        }
    }

    if (!encontrouSaida) {
        printf("- Nenhum caminho direto disponivel.\n");
    }
}

void mostrarAmbiente(int localAtual, struct Ambiente ambientes[]) { 
    int i;

    for(i = 0; i < 8; i++){
        if (localAtual == ambientes[i].id) {
            printf("================%s===============\n\n%s %s", ambientes[i].nome, ambientes[i].arteASCII, ambientes[i].descricao);
            mostrarSaidas(localAtual, ambientes);
        }
    }
} 

int salvarJogo(char *caminho, struct Player jogador, struct Enigma enigmas[]){

    FILE *arquivo = fopen(caminho, "w");

    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        return 0;
    }

    //nome;vida;localAtual;qtd_itens;inventario...;enigmas...
    fprintf(arquivo, "%s;%d;%d;%d;", jogador.nome, jogador.vida, jogador.localAtual, jogador.qtd_itens);

    int i;
    if(jogador.qtd_itens > 0){
        for(i = 0; i < jogador.qtd_itens; i++){
            fprintf(arquivo, "%d;", jogador.inventario[i]);
        }
    }

    for(i = 0; i < 3; i++){
        fprintf(arquivo, "%d;", enigmas[i].resolvido ? 1 : 0);
    }

    fclose(arquivo);
    return 1;
}

int carregarJogo(char *caminho, struct Player *jogador, struct Enigma enigmas[]){

    FILE *arquivo = fopen(caminho, "r");

    if(arquivo == NULL){
        printf("Nenhum arquivo encontrado\n");
        return 0;
    }

    if(fscanf(arquivo, "%49[^;];%d;%d;%d;", jogador->nome, &jogador->vida, &jogador->localAtual, &jogador->qtd_itens) != 4){
        printf("Arquivo de save corrompido ou vazio!\n");
        fclose(arquivo);
        return 0;
    }

    if (jogador->qtd_itens < 0) {
        jogador->qtd_itens = 0;
    } else if (jogador->qtd_itens > 10) {
        jogador->qtd_itens = 10;
    }

    int i;
    for (i = 0; i < jogador->qtd_itens; i++) {
        if (fscanf(arquivo, "%d;", &jogador->inventario[i]) != 1) {
            printf("Arquivo de save incompleto no inventario!\n");
            fclose(arquivo);
            return 0;
        }
    }

    // Carrega o estado dos tres enigmas
    for(i = 0; i < 3; i++){
        int resolvidoInt = 0;
        if (fscanf(arquivo, "%d;", &resolvidoInt) == 1) {
            enigmas[i].resolvido = (resolvidoInt != 0);
        } else {
            enigmas[i].resolvido = false;
        }
    }

    fclose(arquivo);
    return 1;
}

void RealizarAcao(struct Player *jogador, struct Ambiente *Ambientes, struct Item itens[], struct Enigma enigmas[], char *comando, size_t tamanho) {

    if (!comando || tamanho == 0) return;

    if (fgets(comando, (int)tamanho, stdin) != NULL) {
        comando[strcspn(comando, "\n")] = '\0';
        int c;
        for (c = 0; comando[c] != '\0'; c++) {
            comando[c] = (char)toupper((unsigned char)comando[c]);
        }
    } else {
        comando[0] = '\0';
        return;
    }

    char acao[50] = "";
    char objeto[50] = "";
    char copia_linha[128];
    snprintf(copia_linha, sizeof(copia_linha), "%s", comando);

    char *token = strtok(copia_linha, " ");
    if (token != NULL) {
        snprintf(acao, sizeof(acao), "%s", token);

        int j;
        for (j = 0; acao[j] != '\0'; j++) {
            acao[j] = (char)toupper((unsigned char)acao[j]);
        }

        token = strtok(NULL, " "); 
        if (token != NULL) {
            while (*token == ' ') token++;
            snprintf(objeto, sizeof(objeto), "%s", token);
            int m;
            for (m = 0; objeto[m] != '\0'; m++) {
                objeto[m] = (char)toupper((unsigned char)objeto[m]);
            }
        }
    }

    if (strcmp(comando, "VER") == 0 || strcmp(comando, "OLHAR") == 0) {
        mostrarAmbiente(jogador->localAtual, Ambientes);
    }
    else if (strcmp(acao, "DICA") == 0) {
        Dica(*jogador);
    }
    else if (strcmp(acao, "AJUDA") == 0) {
        Ajuda();
    }
    else if (strcmp(acao, "USAR") == 0 && strcmp(objeto, "CURA") == 0) {
        usarCura(jogador, itens);
    }
    else if (strcmp(acao, "INVENTARIO") == 0) {
        mostrarInventario(jogador, itens);
    }
    else if (strcmp(acao, "SALVAR") == 0) {
        if (salvarJogo("save.txt", *jogador, enigmas)) {
            printf("\nJogo salvo com sucesso!\n");
        }
    }
    else if (strcmp(acao, "CARREGAR") == 0) {
        if (carregarJogo("save.txt", jogador, enigmas)) {

            int m;
            for (m = 0; m < 4; m++) {
                itens[m].coletado = false;
                itens[m].utilizado = false;
            }
            for (m = 0; m < jogador->qtd_itens && m < 10; m++) {
                int idItem = jogador->inventario[m];
                if (idItem >= 0 && idItem < 4) {
                    itens[idItem].coletado = true;
                }
            }

            printf("\nJogo carregado com sucesso!\n");
            mostrarAmbiente(jogador->localAtual, Ambientes);
        }
    }
    else if (strcmp(acao, "ENCONTRAR") == 0) {
        if (strlen(objeto) == 0) {
            printf("\nInforme o nome do ambiente. Ex: ENCONTRAR COZINHA\n");
            return;
        }

        int localAlvo = -1;
        int i;
        
        for (i = 0; i < 8; i++) {
            char nomeMaiusculo[50];
            strcpy(nomeMaiusculo, Ambientes[i].nome);
            
            int k;
            for (k = 0; nomeMaiusculo[k] != '\0'; k++) {
                nomeMaiusculo[k] = toupper((unsigned char)nomeMaiusculo[k]);
            }

            if (strcmp(objeto, nomeMaiusculo) == 0) {
                localAlvo = Ambientes[i].id;
                break;
            }
        }

        if (localAlvo == -1) {
            printf("\nAmbiente '%s' nao encontrado no mapa.\n", objeto);
        } else {
            int visitado[8] = {0};
            if (!encontrarAmbiente(Ambientes, jogador->localAtual, localAlvo, visitado)) {
                printf("\nNao ha caminho desbloqueado ate %s no momento.\n", objeto);
            }
        }
    }
}

void Dica(struct Player jogador) {
 
    printf("\n========== DICA ==========\n");
 
    if (jogador.localAtual == 0) { //Quintal
        printf("IR CASA, IR ARVORE, VER CAIXA, IR PORTA");
    }
    else if (jogador.localAtual == 1) { //Salão principal
        printf("IR MESA, IR COMODA, VER RETRATO, IR ARMARIO, VER MANCHAS, IR COZINHA, IR CORREDOR");
    }
    else if (jogador.localAtual == 2) { //Cozinha
        printf("IR GELADEIRA, VER PIA, VER MESA, VER ARMARIO, VER FOGAO, IR SALA, IR CORREDOR");
    }
    else if (jogador.localAtual == 3) { //Corredor
        printf("IR BIBLIOTECA, IR BANHEIRO, IR QUARTO");
    }
    else if (jogador.localAtual == 4) { // Biblioteca
        printf("VER MESA, VER ESTANTE, LER DOCUMENTOS, ABRIR COFRE, IR CORREDOR, LER DOCUMENTO, LER RELATORIO");
    }
    else if (jogador.localAtual == 5) { //Banheiro
        printf("VER DUTO, VER ESPELHO, VER PIA, IR CORREDOR");
    }
    else if (jogador.localAtual == 6) { //Quarto
        printf("VER CAMA, VER CRIADO, LER DIARIO, VER CALENDARIO, ABRIR ARMARIO, IR CORREDOR");
    }
    else if (jogador.localAtual == 7) {
        printf("VER BANCADA, VER RECIPIENTES, LER REGISTROS, VER MONITOR, VER TERMINAL, USAR CARTAO, ATIVAR EMERGENCIA");
    }
}
 
void aplicarDano(struct Player *jogador, int dano) {
    jogador->vida -= dano;
 
    if (jogador->vida < 0) {
        jogador->vida = 0;
    }
}

void usarCura(struct Player *jogador, struct Item itens[]){
    if(itens[2].coletado == true){
        if(itens[2].utilizado == false){

            if(jogador->vida > 0 && jogador->vida < 80){
                jogador->vida += 10;
                itens[2].utilizado = true;
                printf("\nVoce curou 10 de vida, Vida atual: %d", jogador->vida);
            }
            else{
                printf("\nSua vida esta cheia voce nao pode mais se curar.");
            }
        }
        else{
            printf("\nVoce ja utilizou o equipamento medico.");
        }
    }
    else{
        printf("\nVoce não possui itens de cura.");
    }
}

void jogarQuintal(struct Player *jogador, struct Ambiente *ambientes, struct Item *itens, struct Enigma enigmas[]) {
    char comando[100];
    int caiuGalho = 0;
    
    while (jogador->localAtual == 0 && jogador->vida > 0) {
        printf("\nOK, ");
        RealizarAcao(jogador, ambientes, itens, enigmas, comando, sizeof(comando));
 
        if (strcmp(comando, "IR CASA") == 0) {
            printf("\nVoce se aproxima da casa.\n");
            printf("A porta principal esta trancada.\n");
        }
        else if (strcmp(comando, "IR ARVORE") == 0) {
            printf("\nVoce se aproxima da arvore antiga.\n");
 
            if (caiuGalho == 0) {
                printf("Um galho cai sobre sua cabeca!\n");
                aplicarDano(jogador, 10);
                caiuGalho = 1;
 
                printf("Voce perdeu 10 de vida!\n");
                printf("Vida atual: %d\n", jogador->vida);
            }
            else {
                printf("Nao parece haver mais nada aqui.\n");
            }
        }
        else if (strcmp(comando, "VER CAIXA") == 0) {
            if (itens[0].coletado == false) {
                if (jogador->qtd_itens < 10) {
                    printf("\nVoce encontrou uma chave!\n");
                    itens[0].coletado = true;
                    jogador->inventario[jogador->qtd_itens] = itens[0].id;
                    jogador->qtd_itens++;
                } else {
                    printf("\nSeu inventario esta cheio!\n");
                }
            }
            else {
                printf("\nNão tem mais nada.\n");
            }
        }
        else if (strcmp(comando, "IR PORTA") == 0) {
            if (itens[0].coletado == true) {
                printf("\nVoce utiliza a chave.\n");
                printf("A porta se abre lentamente...\n");
                itens[0].utilizado = true;
    
                jogador->localAtual = 1;
                printf("\nVoce entrou na sala principal!\n");
                mostrarAmbiente(jogador->localAtual, ambientes);
            }
            else {
                printf("\nA porta esta trancada. Procure uma chave.\n");
            }
        }
        else if (strcmp(comando, "DICA") == 0 || strcmp(comando, "AJUDA") == 0 || strcmp(comando, "VER") == 0 || strcmp(comando, "OLHAR") == 0 || strcmp(comando, "USAR CURA") == 0 || strcmp(comando, "INVENTARIO") == 0 || strcmp(comando, "SALVAR") == 0 || strcmp(comando, "CARREGAR") == 0 || strncmp(comando, "ENCONTRAR ", 10) == 0) {
        }
        else {
            printf("\nComando invalido!\n");
        }

        ambientes[0].visitado = true;
    }
}

void jogarSala(struct Player *jogador, struct Ambiente *ambientes, struct Item *itens, struct Enigma enigmas[]){ 
    char comando[100];
    int tocar = 0;
    int examinar = 0;

    while (jogador->localAtual == 1 && jogador->vida > 0){
 
        printf("\nOK, ");
        RealizarAcao(jogador, ambientes, itens, enigmas, comando, sizeof(comando));

        if (strcmp(comando, "IR MESA") == 0) {
            printf("\nVoce se aproxima da mesa.\n");
            printf("Nela ha as mesmas manchas da parede.\n");
        }
        else if (strcmp(comando, "IR COMODA") == 0) {
            printf("\nVoce se aproxima da comoda.\n");
            printf("Nela ha um retrato da familia Mendes.\n");
        }
        else if (strcmp(comando, "VER RETRATO") == 0) {
            printf("\nVoce olha atras dele, e vem uma anotação\n");
            puts("O que esta debaixo desta casa nunca deveria ter sido trazido para a superficie.\n"
                "Se os alarmes começarem, nao tente correr. Descubra como desliga-los"
                );
        }
        else if (strcmp(comando, "IR ARMARIO") == 0 || strcmp(comando, "VER ARMARIO") == 0) {
            if (itens[1].coletado == false) {
                if (jogador->qtd_itens < 10) {
                    printf("\nVoce abre o armario e ve algumas baratas passando dentro dele");
                    printf("E logo abaixo voce encontra uma chave enferrujada.\n");
                    itens[1].coletado = true;
                    jogador->inventario[jogador->qtd_itens] = itens[1].id;
                    jogador->qtd_itens++;
                } else {
                    printf("\nSeu inventario esta cheio!\n");
                }
            }
            else {
                printf("\nNao ha mais nada no armario.\n");
            }
        }
        else if (strcmp(comando, "VER MANCHAS") == 0) {
            if(examinar == 0){
                printf("\nVoce chega perto das manchas que são bem escuras e tem o cheiro ruim.\n");
                printf("Voce nunca viu isso antes. Deseja tocar 1(SIM) 2(NAO).\n");
                scanf("%d",&tocar);
                getchar();

                if(tocar == 1){
                    printf("\nVocê toca.\n");
                    printf("A PELE DO SEU DEDO QUEIMA.(PERDE 10 DE VIDA)\n");
                    aplicarDano(jogador, 10);
                }
                else{
                    printf("\nVoce se afasta.\n");
                }

                puts("Nesse momento, Voce escuta passos pesados no andar superior.\n"
                    "Uma voz masculina rouca ecoa pelo corredor: Tem alguém mexendo nas minhas coisas?\n"
                    "É Augusto Mendes.\n"
                    );

                printf("\nVoce tem 20 segundos para se esconder!\n");
                printf("\nLugares disponiveis:\n");
                printf("- ARMARIO\n");
                printf("- MESA\n");

                time_t inicio = time(NULL); // Registra o horario atual para iniciar a contagem dos 20 segundos
                int tempoRestante = 20; // Define o tempo limite para o jogador tomar uma decisao
                int pos = 0;
                int tecla; // Variavel que armazena cada tecla pressionada pelo jogador
                int escondido = 0;
                char esconder[100] = "";
                printf("\nDigite seu comando: ");

                while (difftime(time(NULL), inicio) < 20 && escondido == 0) { // Mantem o programa funcionando enquanto houver tempo e o jogador nao estiver escondido

                    if (_kbhit()) { // Verifica se alguma tecla foi pressionada, sem interromper a contagem do tempo

                        tecla = getch(); // Captura a tecla pressionada pelo jogador

                        if (tecla == '\r') { // Verifica se o jogador pressionou ENTER

                            esconder[pos] = '\0'; // Finaliza a string, indicando onde o comando digitado termina

                            if (strcmp(esconder, "IR ARMARIO") == 0) {
                                printf("\n\nVoce se esconde atras do armario.");
                                escondido = 1; 
                            }

                            else if (strcmp(esconder, "IR MESA") == 0) {
                                printf("\n\nVoce se esconde embaixo da mesa.");
                                escondido = 1; 
                            }

                            else {
                                printf("\nComando invalido! Tente novamente: ");

                                pos = 0; // Reinicia a posicao e limpa o conteudo digitado anteriormente
                                esconder[0] = '\0';
                            }
                        }

                        else if (tecla == '\b' && pos > 0) { // Verifica se o jogador pressionou BACKSPACE e se existe algum caractere para apagar

                            pos--;
                            esconder[pos] = '\0'; // Remove o ultimo caractere digitado
                            printf("\b \b"); // Apaga o caractere da tela
                        }

                        else if (pos < 99 && tecla >= 32 && tecla <= 126) { // Verifica se a tecla digitada representa um caractere visivel e se ainda existe espaco na string

                            esconder[pos] = tecla; // Armazena o caractere na posicao atual da string
                            pos++;
                            printf("%c", tecla); // Exibe o caractere digitado na tela
                        }
                    }

                    int novoTempo = 20 - (int)difftime(time(NULL), inicio); // Calcula quantos segundos ainda restam a partir do horario inicial

                    if (novoTempo != tempoRestante) { // Verifica se o tempo restante mudou

                        tempoRestante = novoTempo; // Atualiza o valor do tempo restante
                        printf("\nTempo restante: %d segundos\n", tempoRestante); // Exibe o tempo atualizado na tela
                        printf("Comando: %s", esconder); // Mostra o comando que o jogador esta digitando
                    }
                }

                if (escondido == 0) { 
                    printf("\n\nVoce demorou demais!\n");
                    printf("Augusto encontrou voce.\n");
                    printf("GAME OVER!\n");
                    jogador->vida = 0;
                }
                else {
                    printf("\nVoce ve ele, sua pele apresenta manchas escuras e pequenas formações semelhantes a fungos. Ele ainda parece humano, mas seus movimentos sao anormais.\n");
                    printf("Augusto nao ve nada e retorna ao segundo andar.\n");
                    printf("Apos essa euforia, se voce ja viu tudo da sala, va para a cozinha\n");
                }

                examinar = 1;
            }
            else{
                printf("\nVoce ja examinou as manchas.\n");
            }
        }
        else if (strcmp(comando, "IR COZINHA") == 0) {
            printf("\nVoce abre a porta.\n");
            jogador->localAtual = 2;
            printf("\nVoce chegou a cozinha!\n");
            mostrarAmbiente(jogador->localAtual, ambientes);
        }
        else if (strcmp(comando, "IR CORREDOR") == 0) {
            printf("\nVoce caminha em direcao ao corredor.\n");
            printf("O ambiente fica cada vez mais escuro...\n");
            jogador->localAtual = 3;
            printf("\nVoce chegou ao corredor!\n");
            mostrarAmbiente(jogador->localAtual, ambientes);
        }
        else if (strcmp(comando, "DICA") == 0 || strcmp(comando, "AJUDA") == 0 || strcmp(comando, "VER") == 0 || strcmp(comando, "OLHAR") == 0 || strcmp(comando, "USAR CURA") == 0 || strcmp(comando, "INVENTARIO") == 0 || strcmp(comando, "SALVAR") == 0 || strcmp(comando, "CARREGAR") == 0 || strncmp(comando, "ENCONTRAR ", 10) == 0) {
        }
        else {
            printf("\nComando invalido!\n");
        } 

        ambientes[1].visitado = true;
    }
}

void jogarCozinha(struct Player *jogador, struct Ambiente *ambientes, struct Item *itens, struct Enigma enigmas[]){

    char comando[100];
    int geladeira = 0;
    int pia = 0;
    int mesa = 0;
    int armario = 0;
    int fogao = 0;

    while (jogador->localAtual == 2 && jogador->vida > 0){

        printf("\nOK, ");
        RealizarAcao(jogador, ambientes, itens, enigmas, comando, sizeof(comando));

        if(strcmp(comando, "IR GELADEIRA") == 0 || strcmp(comando, "VER GELADEIRA") == 0){
            if(geladeira == 0){
                if (jogador->qtd_itens < 10) {
                    printf("\nVoce abre a geladeira.\n");
                    printf("Um cheiro extremamente desagradavel sai dela.\n");
                    printf("Entre alguns alimentos estragados, VOCE ENCONTRA UM MEDICAMENTO!.\n");

                    itens[2].coletado = true;
                    jogador->inventario[jogador->qtd_itens] = itens[2].id;
                    jogador->qtd_itens++;
                } else {
                    printf("\nSeu inventario esta cheio!\n");
                }
                geladeira = 1;
            }
            else{
                printf("\nA geladeira ja foi vasculhada.\n");
            }
        }
        else if(strcmp(comando, "VER PIA") == 0){
            if(pia == 0){
                printf("\nVoce se aproxima da pia.\n");
                printf("Uma substancia escura escorre pela torneira.\n");
                printf("A agua parece estar contaminada.\n");
                pia = 1;
            }
            else{
                printf("\nVoce ja examinou a pia.\n");
            }
        }
        else if(strcmp(comando, "VER MESA") == 0){
            if(mesa == 0){
                printf("\nVoce encontra um pequeno bilhete molhado.\n");
                puts("\n'Augusto disse que precisamos continuar nos alimentando normalmente."
                     "\nMas ninguem mais consegue comer como antes.'");
                mesa = 1;
            }
            else{
                printf("\nVoce ja examinou a mesa.\n");
            }
        }
        else if(strcmp(comando, "VER ARMARIO") == 0){
            if(armario == 0){
                printf("\nVoce abre o armario.\n");
                printf("Não tem nada!\n");
                armario = 1;
            }
            else{
                printf("\nO armario ja foi vasculhada.\n");
            }
        }
        else if(strcmp(comando, "VER FOGAO") == 0){
            if(fogao == 0){
                printf("\nVoce examina o fogao.\n");
                printf("Existem restos de comida completamente deteriorados.\n");
                printf("Parece que alguem preparou uma refeicao recentemente.\n");
                fogao = 1;
            }
            else{
                printf("\nVoce ja examinou o fogao.\n");
            }
        }
        else if(strcmp(comando, "IR SALA") == 0){
            printf("\nVoce retorna para a sala principal.\n");
            jogador->localAtual = 1;
            mostrarAmbiente(jogador->localAtual, ambientes);
        }
        else if(strcmp(comando, "IR CORREDOR") == 0){
            printf("\nVoce sai da cozinha e segue em direcao ao corredor.\n");
            jogador->localAtual = 3;
            mostrarAmbiente(jogador->localAtual, ambientes);
        }
        else if (strcmp(comando, "DICA") == 0 || strcmp(comando, "AJUDA") == 0 || strcmp(comando, "VER") == 0 || strcmp(comando, "OLHAR") == 0 || strcmp(comando, "USAR CURA") == 0 || strcmp(comando, "INVENTARIO") == 0 || strcmp(comando, "SALVAR") == 0 || strcmp(comando, "CARREGAR") == 0 || strncmp(comando, "ENCONTRAR ", 10) == 0) {
        }
        else{
            printf("\nComando invalido!\n");
        }

        ambientes[2].visitado = true;
    }
}

void jogarCorredor(struct Player *jogador, struct Ambiente *ambientes, struct Item *itens, struct Enigma enigmas[]){

    char comando[100];

    while (jogador->localAtual == 3 && jogador->vida > 0){

        printf("\nOK, ");
        RealizarAcao(jogador, ambientes, itens, enigmas, comando, sizeof(comando));

        if(strcmp(comando, "IR BIBLIOTECA") == 0){
            printf("\nVoce caminha em direcao a porta da biblioteca.\n");
            printf("Voce abre a porta.\n");
            jogador->localAtual = 4;
            printf("Você chegou na biblioteca.\n");
            mostrarAmbiente(jogador->localAtual, ambientes);
        }
        else if(strcmp(comando, "IR BANHEIRO") == 0){
            printf("\nVoce caminha em direcao a porta do banheiro.\n");
            printf("Voce abre a porta.\n");
            jogador->localAtual = 5;
            printf("Você chegou no banheiro.\n");
            mostrarAmbiente(jogador->localAtual, ambientes);
        }
        else if(strcmp(comando, "IR QUARTO") == 0){
            if(enigmas[0].resolvido == true){
                printf("\nVoce abre a porta do quarto de Augusto.\n");
                jogador->localAtual = 6;
                mostrarAmbiente(jogador->localAtual, ambientes);
            }
            else{
                printf("\nA porta esta trancada.\n");
                printf("Parece que existe um mecanismo de seguranca.\n");
            }
        }
        else if(strcmp(comando, "IR SALA") == 0){
            printf("\nVoce volta para a sala principal.\n");
            jogador->localAtual = 1;
            mostrarAmbiente(jogador->localAtual, ambientes);
        }
        else if (strcmp(comando, "DICA") == 0 || strcmp(comando, "AJUDA") == 0 || strcmp(comando, "VER") == 0 || strcmp(comando, "OLHAR") == 0 || strcmp(comando, "USAR CURA") == 0 || strcmp(comando, "INVENTARIO") == 0 || strcmp(comando, "SALVAR") == 0 || strcmp(comando, "CARREGAR") == 0 || strncmp(comando, "ENCONTRAR ", 10) == 0) {
        }
        else {
            printf("\nComando invalido!\n");
        } 

        ambientes[3].visitado = true;
    }        
}

int resolverCofre(int segundos) {

    time_t inicio = time(NULL); // Registra o horario atual para iniciar a contagem do tempo
    int tempoRestante = segundos; // Define o tempo restante inicialmente com o valor recebido pela variavel segundos
    int pos = 0; // Controla a posicao onde o proximo digito sera armazenado na string
    int tecla; // Variavel que armazena cada tecla pressionada pelo jogador
    char senha[10] = "";

    printf("\nSENSOR ATIVADO!\n");
    printf("Voce tem 60 segundos para abrir o cofre!\n");
    printf("\nDigite a senha: ");

    while (difftime(time(NULL), inicio) < segundos) { // Mantem o programa funcionando enquanto o tempo nao acabar

        if (_kbhit()) { // Verifica se alguma tecla foi pressionada sem interromper a contagem do tempo

            tecla = getch(); // Captura a tecla pressionada pelo jogador

            if (tecla == '\r') { // Verifica se o jogador pressionou ENTER

                senha[pos] = '\0'; // Finaliza a string, indicando onde a senha termina

                if (strcmp(senha, "2307") == 0) { // Verifica se a senha digitada corresponde a senha correta

                    return 1; // Retorna 1 indicando que o jogador conseguiu abrir o cofre
                }

                printf("\nSenha incorreta! Tente novamente: ");

                pos = 0; // Reinicia a posicao para permitir digitar uma nova senha
                senha[0] = '\0'; // Limpa o conteudo anterior da string
            }

            else if (tecla == '\b' && pos > 0) { // Verifica se o jogador pressionou BACKSPACE e se existe algum digito para apagar

                pos--;
                senha[pos] = '\0'; // Remove o ultimo digito digitado
                printf("\b \b"); // Apaga o digito da tela
            }

            else if (tecla >= '0' && tecla <= '9' && pos < 9) { // Verifica se a tecla pressionada e um numero e se ainda existe espaco na string

                senha[pos] = tecla; // Armazena o numero digitado na posicao atual da string
                pos++;
                printf("%c", tecla); // Exibe o numero digitado na tela
            }
        }

        int novoTempo = segundos - (int)difftime(time(NULL), inicio); // Calcula quantos segundos ainda restam para o jogador abrir o cofre
 
        if (novoTempo != tempoRestante) { // Verifica se o tempo restante sofreu alguma alteracao

            tempoRestante = novoTempo;
            printf("\nTempo restante: %d segundos\n", tempoRestante);
            printf("Senha: %s", senha);
        }
    }

    return 0;
}

void jogarBiblioteca(struct Player *jogador, struct Ambiente *ambientes, struct Item *itens, struct Enigma enigmas[]) {

    char comando[100];

    int mesa = 0;
    int estante = 0;
    int documentos = 0;
    int relatoriocomposto = 0;
    int documentoscontencao = 0;

    while (jogador->localAtual == 4 && jogador->vida > 0) {

        printf("\nOK, ");
        RealizarAcao(jogador, ambientes, itens, enigmas, comando, sizeof(comando));

        if (strcmp(comando, "VER MESA") == 0) {
            if (mesa == 0) {
                printf("\nVoce se aproxima da mesa.\n");
                printf("Existem diversos documentos espalhados sobre ela.\n");
                printf("Alguns parecem estar relacionados a pesquisas cientificas.\n");
                mesa = 1;
            }
            else {
                printf("\nVoce ja examinou a mesa.\n");
            }
        }
        else if (strcmp(comando, "VER ESTANTE") == 0) {
            if (estante == 0) {
                printf("\nVoce observa os livros da estante.\n");
                printf("Algo parece estranho na parte inferior.\n");
                printf("Ao afastar alguns livros, voce encontra um cofre escondido!\n");
                estante = 1;
            }
            else {
                printf("\nO cofre continua escondido atras dos livros.\n");
            }
        }
        else if (strcmp(comando, "LER DOCUMENTOS") == 0) {
            if (mesa == 1) {
                if (documentos == 0) {
                    printf("\n========== DOCUMENTOS ==========\n");
                    puts("\nREGISTRO DE EXPERIMENTOS:"
                         "\nProjeto M-13."
                         "\nOs primeiros testes foram iniciados em 2023.");
                    puts("\nANOTACAO DO PESQUISADOR:"
                         "\nO projeto comecou no mes 07."
                         "\nAugusto exige que essas informacoes sejam utilizadas"
                         "\nnos mecanismos de seguranca.");
                    puts("\nREGISTRO DE SEGURANCA:"
                         "\nO cofre utiliza uma senha de quatro digitos."
                         "\nNos documentos tem dicas sobre ela.");
                    printf("\nVoce encontrou pistas sobre a senha do cofre.\n");
                    documentos = 1;
                }
                else {
                    printf("\nVoce ja leu os documentos.\n");
                }
            }
            else {
                printf("\nPrimeiro examine a mesa.\n");
            }
        }
        else if (strcmp(comando, "ABRIR COFRE") == 0) {
            if (enigmas[0].resolvido == true) {
                printf("\nO cofre ja esta aberto.\n");
            }
            else if (estante == 0) {
                printf("\nVoce ainda nao encontrou o cofre.\n");
            }
            else if (documentos == 0) {
                printf("\nVoce precisa investigar os documentos antes.\n");
            }
            else {
                printf("\nVoce se aproxima do cofre.\n");
                printf("Ao tentar acessar o mecanismo, um sensor e ativado!\n");

                if (resolverCofre(60) == 1) {
                    printf("\nSENHA CORRETA!\n");
                    printf("O cofre foi aberto.\n");
                    enigmas[0].resolvido = true;

                    printf("\nDentro do cofre voce encontra:\n");
                    if (jogador->qtd_itens < 10) {
                        printf("- Um cartao de acesso ao laboratorio.\n");
                        itens[3].coletado = true;
                        jogador->inventario[jogador->qtd_itens] = itens[3].id;
                        jogador->qtd_itens++;
                    }
                    printf("- Relatorios sobre o Composto M-13.\n");
                    relatoriocomposto = 1;
                    printf("- Documentos sobre o sistema de contencao.\n");
                    documentoscontencao = 1;

                    printf("\nO alarme e desativado.\n");
                    printf("Os passos de Augusto se afastam lentamente...\n");
                }
                else {
                    printf("\nO tempo acabou!\n");
                    printf("Augusto encontrou voce na biblioteca.\n");
                    printf("GAME OVER!\n");
                    jogador->vida = 0;
                }
            }
        }
        else if((strcmp(comando, "LER RELATORIO") == 0)){
            if(relatoriocomposto == 1){
                puts("\nPROJETO M-13 — RELATÓRIO DE PESQUISA\n"
                "Data: 07/2023\n"
                "Responsavel: Dr. Augusto Mendes\n"
                "Classificacao: Confidencial\n"
                "\nObjetivo do projeto:\n"
                "\nO Composto M-13 foi desenvolvido com o objetivo de estimular a regeneracao celular e acelerar a recuperacao de tecidos danificados.\n"
                "\nResultados dos experimentos:\n"
                "- Os primeiros testes apresentaram resultados positivos na regeneracao de tecidos.\n"
                "- Os individuos expostos demonstraram alterações no sistema nervoso.\n"
                "- Foram registrados episodios de agressividade extrema e perda de controle comportamental.\n"
                "- Em estagios avancados, surgiram alteracoes fisicas e crescimento de estruturas semelhantes a fungos pelo corpo.\n"
                "\nObservacao do pesquisador:\n"
                "Os resultados são promissores, mas os efeitos neurologicos continuam sendo um problema. A familia Mendes apresentou reacoes inesperadas apos a exposicao ao composto.\n"
                "\nUltima anotacao:\n"
                "Os experimentos devem continuar. Nao podemos permitir que o projeto seja encerrado.\n"
                "\nIndividuo J-02 apresenta resistencia incomum ao composto. Permanece isolado na instalação até nova avaliacao.\n");
            }
            else{
                printf("Voce nao achou esse relatorio.\n");
            }
        }
        else if((strcmp(comando, "LER DOCUMENTO") == 0)){
            if(documentoscontencao == 1){
                puts("\nPROTOCOLO DE CONTENCAO — INSTALAÇÃO MENDES\n"
                "\nClassificacao: Risco biologico elevado.\n"
                "\nAVISO:\n"
                "Após os ultimos incidentes, foram estabelecidas medidas de seguranca para evitar a propagacao do Composto M-13.\n"
                "\nProcedimentos de segurança:\n"
                "1. Evite contato fisico com individuos infectados.\n"
                "2. Não permaneca em areas onde houver sinais de atividade biologica.\n"
                "3. Portas de contencao devem permanecer trancadas.\n"
                "4. O sistema de alarme deve ser utilizado apenas em situacoes extremas.\n"
                "ATENCAO — SISTEMA DE ALARME:\n"
                "\nOs alarmes sonoros podem atrair individuos infectados para a origem do sinal.\n"
                "A ativacao desnecessária do sistema pode comprometer toda a instalacao.\n"
                "\nUltima atualizacao:\n"
                "Apos a falha no sistema de contencao, os individuos infectados passaram a circular livremente por determinadas areas da propriedade. A instalacao nao e mais considerada segura.\n");
            }
            else{
                printf("Voce nao achou este documento.\n");
            }
        }
        else if (strcmp(comando, "IR CORREDOR") == 0) {
            printf("\nVoce sai da biblioteca e retorna ao corredor.\n");
            jogador->localAtual = 3;
            mostrarAmbiente(jogador->localAtual, ambientes);
        }
        else if (strcmp(comando, "DICA") == 0 || strcmp(comando, "AJUDA") == 0 || strcmp(comando, "VER") == 0 || strcmp(comando, "OLHAR") == 0 || strcmp(comando, "INVENTARIO") == 0 || strcmp(comando, "SALVAR") == 0 || strcmp(comando, "CARREGAR") == 0 || strncmp(comando, "ENCONTRAR ", 10) == 0) {
        }
        else {
            printf("\nComando invalido!\n");
        }

        ambientes[4].visitado = true;
    }
}

void jogarBanheiro(struct Player *jogador, struct Ambiente *ambientes, struct Item *itens, struct Enigma enigmas[]){
    
    char comando[100];
    int duto = 0;
    int espelho = 0;
    int pia = 0;

    while (jogador->localAtual == 5 && jogador->vida > 0) {

        printf("\nOK, ");
        RealizarAcao(jogador, ambientes, itens, enigmas, comando, sizeof(comando));

        if(strcmp(comando, "VER DUTO") == 0 || strcmp(comando, "OLHAR DUTO") == 0){
            if(duto == 0){
                printf("\nVoce se aproxima do duto de ventilacao.\n");
                printf("O interior esta completamente escuro.\n");
                printf("Voce aproxima o rosto para tentar enxergar melhor...\n");
                printf("\nAAAAAAAAH! UM RATO!\n");
                printf("O animal salta para fora do duto!\n");
                printf("Voce se assusta, recua rapidamente e bate a cabeca na parede!\n");

                aplicarDano(jogador, 50);

                printf("\nVoce perdeu 50 de vida!\n");
                printf("Vida atual: %d\n", jogador->vida);
                duto = 1;
            }
            else{
                printf("\nVoce olha novamente para o duto.\n");
                printf("O rato ja desapareceu. Melhor nao mexer nisso novamente.\n");
            }
        }
        else if(strcmp(comando, "VER ESPELHO") == 0){
            if(espelho == 0){
                printf("\nVoce limpa parte do espelho embaçado.\n");
                printf("Seu reflexo parece estranho sob a luz fraca.\n");
                printf("Por um instante, voce tem a impressao de ver alguem atras de voce...\n");
                espelho = 1;
            }
            else{
                printf("\nVoce olha novamente para o espelho.\n");
                printf("Apenas seu reflexo aparece.\n");
            }
        }
        else if(strcmp(comando, "VER PIA") == 0){
            if(pia == 0){
                printf("\nVoce se aproxima da pia.\n");
                printf("A torneira esta enferrujada e pinga lentamente.\n");
                printf("Uma substancia escura cobre o ralo.\n");
                printf("Parece ser a mesma substancia encontrada nas paredes da sala.\n");
                pia = 1;
            }
            else{
                printf("\nVoce ja examinou a pia.\n");
            }
        }
        else if(strcmp(comando, "IR CORREDOR") == 0){
            printf("\nVoce abre a porta e retorna ao corredor.\n");
            jogador->localAtual = 3;
            mostrarAmbiente(jogador->localAtual, ambientes);
        }
        else if (
            strcmp(comando, "DICA") == 0 ||
            strcmp(comando, "AJUDA") == 0 ||
            strcmp(comando, "VER") == 0 ||
            strcmp(comando, "OLHAR") == 0 ||
            strcmp(comando, "USAR CURA") == 0 ||
            strcmp(comando, "INVENTARIO") == 0 ||
            strcmp(comando, "SALVAR") == 0 ||
            strcmp(comando, "CARREGAR") == 0 ||
            strncmp(comando, "ENCONTRAR ", 10) == 0
        ){
        }
        else{
            printf("\nComando invalido!\n");
        }

        ambientes[5].visitado = true;
    }
}

int resolverSenhaQuarto(int segundos) {

    time_t inicio = time(NULL); //Registra o horario atual para iniciar a contagem do tempo
    int tempoRestante = segundos; //Define o tempo restante inicialmente
    int pos = 0; //Controla a posicao onde o proximo digito sera armazenado
    int tecla; //Armazena cada tecla pressionada pelo jogador
    char senha[10] = ""; 

    printf("\nSENSOR ATIVADO!\n"); 
    printf("VOCE TEM 180 SEGUNDOS PARA ABRIR O COMPARTIMENTO!\n"); 
    printf("\nDigite a senha: ");

    while (difftime(time(NULL), inicio) < segundos) { //Mantem o programa funcionando enquanto o tempo nao acabar
        if (_kbhit()) { //Verifica se alguma tecla foi pressionada sem interromper a contagem do tempo
            tecla = getch(); //Captura a tecla pressionada pelo jogador

            if (tecla == '\r') { //Verifica se o jogador pressionou ENTER
                senha[pos] = '\0'; //Finaliza a string, indicando onde a senha termina

                if (strcmp(senha, "072324") == 0) { //Verifica se a senha digitada esta correta
                    return 1; //Retorna 1 indicando que o compartimento foi aberto
                }

                printf("\nSenha incorreta! Tente novamente: "); 
                pos = 0; //Reinicia a posicao para permitir digitar uma nova senha
                senha[0] = '\0'; //Limpa o conteudo anterior da string
            }
            else if (tecla == '\b' && pos > 0) { //Verifica se o jogador pressionou BACKSPACE e se existe algum digito para apagar
                pos--; 
                senha[pos] = '\0'; //Remove o ultimo digito digitado
                printf("\b \b"); //Apaga o digito da tela
            }
            else if (tecla >= '0' && tecla <= '9' && pos < 9) { // Verifica se a tecla e um numero e se ainda existe espaco na string
                senha[pos] = tecla; //Armazena o numero digitado na posicao atual
                pos++; 
                printf("%c", tecla); //Exibe o numero digitado na tela
            }
        }

        int novoTempo = segundos - (int)difftime(time(NULL), inicio); //Calcula quantos segundos ainda restam

        if (novoTempo != tempoRestante) { //Verifica se o tempo restante mudou
            tempoRestante = novoTempo; //Atualiza o tempo restante
            printf("\nTempo restante: %d segundos\n", tempoRestante);
            printf("Senha: %s", senha);
        }
    }

    return 0; //Retorna 0 indicando que o tempo acabou e o compartimento nao foi aberto
}

void jogarQuarto(struct Player *jogador, struct Ambiente *ambientes, struct Item *itens, struct Enigma enigmas[]) {

    char comando[100];

    int cama = 0;
    int criado = 0;
    int diario = 0;
    int calendario = 0;
    int passagem = 0;
    int cela = 0;

    while (jogador->localAtual == 6 && jogador->vida > 0) {

        printf("\nOK, ");
        RealizarAcao(jogador, ambientes, itens, enigmas, comando, sizeof(comando));

        if (strcmp(comando, "VER CAMA") == 0) {
            if (cama == 0) {
                printf("\nVoce se aproxima da cama de Augusto.\n");
                printf("Os lencois estao completamente sujos.\n");
                printf("Existem marcas profundas de arranhoes na madeira.\n");
                printf("Parece que alguem tentou arrastar a cama.\n");
                cama = 1;
            }
            else {
                printf("\nVoce ja examinou a cama.\n");
            }
        }
        else if (strcmp(comando, "VER CRIADO") == 0) {
            if (criado == 0) {
                printf("\nVoce abre a gaveta do criado-mudo.\n");
                printf("Dentro dela encontra um diario antigo.\n");
                printf("A capa possui as iniciais A.M.\n");
                criado = 1;
            }
            else {
                printf("\nA gaveta ja foi examinada.\n");
            }
        }
        else if (strcmp(comando, "LER DIARIO") == 0) {
            if (criado == 1 && diario == 0) {
                puts("\n========== DIARIO DE AUGUSTO ==========\n"
                     "\n23 de julho de 2024."
                     "\nO rapaz chamado Jailson descobriu a instalacao."
                     "\nNao posso permitir que ele deixe a propriedade."
                     "\nPreciso mante-lo isolado ate encontrar uma cura."
                     "\n\nO mecanismo do armario continua protegido."
                     "\nRegistrei a data do isolamento para nao esquecer."
                     "\nJULHO DE 2024. Nunca devo esquecer essa data."
                     "\n\nMinha familia ainda pode ser salva."
                     "\nNao permitirei que ninguem atrapalhe isso.");
                diario = 1;
            }
            else if (diario == 1) {
                printf("\nVoce ja leu o diario.\n");
            }
            else {
                printf("\nPrimeiro procure algo no criado-mudo.\n");
            }
        }
        else if (strcmp(comando, "VER CALENDARIO") == 0) {
            if (calendario == 0) {
                printf("\nVoce observa um calendario pendurado na parede.\n");
                printf("O calendario esta aberto em JULHO DE 2024.\n");
                printf("O dia 23 esta circulado com uma caneta vermelha.\n");
                calendario = 1;
            }
            else {
                printf("\nVoce ja examinou o calendario.\n");
            }
        }
        else if (strcmp(comando, "ABRIR ARMARIO") == 0 || strcmp(comando, "VER ARMARIO") == 0) {
            if (enigmas[1].resolvido == true) {
                printf("\nO compartimento ja foi aberto.\n");
            }
            else if (diario == 0 || calendario == 0) {
                printf("\nO armario possui um mecanismo numerico.\n");
                printf("Voce precisa investigar o quarto para descobrir a senha.\n");
            }
            else {
                printf("\nVoce encontra um pequeno teclado numerico.\n");
                printf("O mecanismo parece estar conectado a um sensor.\n");

                if (resolverSenhaQuarto(180) == 1) {
                    printf("\nSENHA CORRETA!\n");
                    printf("O mecanismo foi desbloqueado.\n");
                    enigmas[1].resolvido = true;

                    printf("\nCLAC!\n");
                    printf("Uma parte do armario se desloca.\n");
                    printf("Uma parede falsa se abre lentamente.\n");
                    printf("\nVoce encontrou uma passagem secreta!\n");
                    passagem = 1;
                }
                else {
                    printf("\nO TEMPO ACABOU!\n");
                    printf("Os passos de Augusto se aproximam.\n");
                    printf("A porta do quarto se abre violentamente.\n");
                    printf("\nAugusto: Eu avisei que ninguem deveria entrar aqui!\n");
                    printf("\nGAME OVER!\n");
                    jogador->vida = 0;
                }
            }
        }
        else if (strcmp(comando, "IR PASSAGEM") == 0) {
            if (passagem == 1 || enigmas[1].resolvido == true) {
                printf("\nVoce atravessa a passagem estreita.\n");
                printf("O ar e umido e o cheiro de mofo e intenso.\n");
                printf("Ao fundo, voce escuta alguem se movimentando.\n");
                printf("\nUma cela aparece diante de voce.\n");
                cela = 1;

                if (itens[1].coletado == false) {
                    printf("\nA cela esta trancada.\n");
                    printf("Voce precisa encontrar uma chave adequada.\n");
                }
                else if (itens[1].utilizado == false) {
                    printf("\nVoce utiliza a chave enferrujada na fechadura.\n");
                    printf("A fechadura gira com dificuldade...\n");
                    itens[1].utilizado = true;
                    printf("\nA porta finalmente se abre!\n");

                    puts("\nJailson: Robson...? E voce mesmo?"
                        "\n\nRobson: JAILSON! Meu Deus... voce ta vivo!"
                        "\n\nJailson: Voce nao devia ter vindo."
                        "\n\nRobson: Eu recebi sua carta. Vim te tirar daqui."
                        "\n\nJailson: Entao precisamos ir ate o laboratorio."
                        "\nA saida principal nao abre mais."
                        "\n\nRobson: O que fizeram com voce?"
                        "\n\nJailson: Depois eu explico. Mas escuta..."
                        "\nO velho ainda esta aqui."
                        "\nEle nao vai deixar a gente sair.");

                    printf("\nJailson entrega uma anotacao a Robson.\n");
                    printf("Nela existem informacoes sobre o sistema de emergencia.\n");
                    printf("\nJailson: Preciso ficar escondido aqui.\n");
                    printf("Desative o sistema de contencao no laboratorio.\n");
                    printf("\nJailson permanece na passagem secreta.\n");
                    printf("Voce segue em direcao ao laboratorio.\n");

                    jogador->localAtual = 7;
                    mostrarAmbiente(jogador->localAtual, ambientes);
                }
                else {
                    printf("\nA cela ja foi aberta.\n");
                }
            }
            else {
                printf("\nVoce ainda nao encontrou nenhuma passagem.\n");
            }
        }
        else if (strcmp(comando, "IR CORREDOR") == 0) {
            printf("\nVoce retorna ao corredor.\n");
            jogador->localAtual = 3;
            mostrarAmbiente(jogador->localAtual, ambientes);
        }
        else if (strcmp(comando, "DICA") == 0 ||
                 strcmp(comando, "AJUDA") == 0 ||
                 strcmp(comando, "VER") == 0 ||
                 strcmp(comando, "OLHAR") == 0 ||
                 strcmp(comando, "INVENTARIO") == 0 ||
                 strcmp(comando, "SALVAR") == 0 ||
                 strcmp(comando, "CARREGAR") == 0 ||
                 strncmp(comando, "ENCONTRAR ", 10) == 0) {
        }
        else {
            printf("\nComando invalido!\n");
        }

        ambientes[6].visitado = true;
    }
}

int resolverSenhaLaboratorio(int segundos) {

    time_t inicio = time(NULL);
    int tempoRestante = segundos;
    int pos = 0;
    int tecla;
    char senha[10] = "";

    printf("\n====================================\n");
    printf("       PROTOCOLO DE CONTENCAO       \n");
    printf("====================================\n");

    printf("\nSENSOR PRINCIPAL ATIVADO!\n");
    printf("VOCE TEM 180 SEGUNDOS!\n");
    printf("\nDigite a sequencia de emergencia: ");

    while (difftime(time(NULL), inicio) < segundos) {

        if (_kbhit()) {

            tecla = getch();

            if (tecla == '\r') {

                senha[pos] = '\0';

                if (strcmp(senha, "230713") == 0) {
                    return 1;
                }

                printf("\nSequencia incorreta! Tente novamente: ");

                pos = 0;
                senha[0] = '\0';
            }

            else if (tecla == '\b' && pos > 0) {

                pos--;
                senha[pos] = '\0';

                printf("\b \b");
            }

            else if (tecla >= '0' && tecla <= '9' && pos < 9) {

                senha[pos] = tecla;
                pos++;

                printf("%c", tecla);
            }
        }

        int novoTempo = segundos - (int)difftime(time(NULL), inicio);

        if (novoTempo != tempoRestante) {

            tempoRestante = novoTempo;

            printf("\nTempo restante: %d segundos\n", tempoRestante);
            printf("Sequencia: %s", senha);
        }
    }

    return 0;
}

void jogarLaboratorio(struct Player *jogador, struct Ambiente *ambientes, struct Item *itens, struct Enigma enigmas[]) {

    char comando[100];

    int bancada = 0;
    int recipientes = 0;
    int registros = 0;
    int monitor = 0;
    int terminal = 0;
    int cartaoInserido = 0;

    while (jogador->localAtual == 7 && jogador->vida > 0) {

        printf("\nOK, ");
        RealizarAcao(jogador, ambientes, itens, enigmas, comando, sizeof(comando));

        // EXAMINAR BANCADA
        if (strcmp(comando, "VER BANCADA") == 0) {

            if (bancada == 0) {
                printf("\nVoce se aproxima de uma bancada metalica.\n");
                printf("Existem instrumentos cirurgicos espalhados sobre ela.\n");
                printf("Alguns estao manchados por uma substancia escura.\n");
                printf("Voce percebe que os experimentos eram realizados aqui.\n");

                bancada = 1;
            }
            else {
                printf("\nVoce ja examinou a bancada.\n");
            }
        }

        // EXAMINAR RECIPIENTES
        else if (strcmp(comando, "VER RECIPIENTES") == 0) {

            if (recipientes == 0) {
                printf("\nVoce observa diversos recipientes de vidro.\n");
                printf("Alguns estao quebrados e outros ainda possuem um liquido escuro.\n");
                printf("Dentro de um deles existem estruturas semelhantes a fungos.\n");
                printf("\nUma etiqueta chama sua atencao: COMPOSTO M-13.\n");

                recipientes = 1;
            }
            else {
                printf("\nVoce ja examinou os recipientes.\n");
            }
        }

        // EXAMINAR REGISTROS
        else if (strcmp(comando, "LER REGISTROS") == 0) {

            if (registros == 0) {

                printf("\n========== REGISTROS DO LABORATORIO ==========\n");

                puts("\nPROJETO M-13:"
                    "\nO composto foi desenvolvido para acelerar a regeneracao celular."
                    "\nOs primeiros resultados foram considerados promissores."
                    "\nEntretanto, os individuos expostos apresentaram alteracoes"
                    "\nneurologicas e comportamentais."
                    "\n\nREGISTRO DE SEGURANCA:"
                    "\nO sistema de contencao deve permanecer ativado."
                    "\nA desativacao exige um cartao de acesso e uma senha."
                    "\n\nULTIMA ANOTACAO:"
                    "\nA senha de emergencia utiliza os numeros relacionados"
                    "\nao inicio do Projeto M-13."
                    "\n\nO registro esta assinado por Augusto Mendes."
                    "\n A sequencia de emergencia é formada pela data de registro do compartimento de Augusto, seguida pela identificacao do composto experimental.");

                registros = 1;
            }
            else {
                printf("\nVoce ja leu os registros.\n");
            }
        }

        // EXAMINAR MONITOR
        else if (strcmp(comando, "VER MONITOR") == 0) {

            if (monitor == 0) {
                printf("\nVoce observa um monitor ligado.\n");
                printf("Na tela aparecem informacoes sobre a Fazenda Mendes.\n");
                printf("\nSTATUS DA INSTALACAO: CRITICO\n");
                printf("COMPOSTO M-13: ATIVO\n");
                printf("SISTEMA DE CONTENCAO: ATIVADO\n");
                printf("ACESSO AO TERMINAL: BLOQUEADO\n");
                printf("\nUma mensagem aparece na tela:\n");
                printf("\"A desativacao deve ser realizada manualmente.\"\n");

                monitor = 1;
            }
            else {
                printf("\nO monitor continua exibindo o mesmo aviso.\n");
            }
        }

        // EXAMINAR TERMINAL
        else if (strcmp(comando, "VER TERMINAL") == 0) {

            if (terminal == 0) {
                printf("\nVoce encontra um terminal de seguranca.\n");
                printf("Ele controla o sistema de contencao do laboratorio.\n");
                printf("Existe um leitor de cartoes e um teclado numerico.\n");
                printf("\nUma mensagem aparece:\n");
                printf("\"ACESSO RESTRITO - IDENTIFICACAO NECESSARIA.\"\n");

                terminal = 1;
            }
            else {
                printf("\nO terminal continua aguardando acesso.\n");
            }
        }

        // UTILIZAR CARTAO DE ACESSO
        else if (strcmp(comando, "USAR CARTAO") == 0) {

            if (terminal == 0) {
                printf("\nPrimeiro examine o terminal.\n");
            }
            else if (itens[3].coletado == false) {
                printf("\nVoce nao possui o cartao de acesso.\n");
            }
            else if (cartaoInserido == 1) {
                printf("\nO cartao ja foi utilizado no terminal.\n");
            }
            else {
                printf("\nVoce aproxima o cartao do leitor.\n");
                printf("O terminal emite um sinal sonoro.\n");
                printf("\nACESSO AUTORIZADO!\n");
                printf("Aguardando senha de emergencia...\n");

                cartaoInserido = 1;
                itens[3].utilizado = true;
            }
        }

        // ATIVAR SISTEMA DE EMERGENCIA
        else if (strcmp(comando, "ATIVAR EMERGENCIA") == 0) {

            int todosVisitados = 1;
            int i;

            for (i = 0; i < 7; i++) {
                if (ambientes[i].visitado == false) {
                    todosVisitados = 0;
                }
            }

            if (terminal == 0 || monitor == 0 || registros == 0 || bancada == 0 || recipientes == 0) {
                printf("\nVoce ainda precisa investigar o laboratorio.\n");
            }
            else if (enigmas[0].resolvido == false || enigmas[1].resolvido == false) {
                printf("\nO sistema ainda nao reconhece todas as etapas anteriores.\n");
            }
            else if (todosVisitados == 0) {
                printf("\nO sistema indica que existem areas da propriedade ainda nao investigadas.\n");
            }
            else if (cartaoInserido == 0) {
                printf("\nO terminal exige um cartao de acesso.\n");
            }
            else {
                printf("\nVoce inicia o procedimento de emergencia.\n");
                printf("O terminal solicita a senha de desativacao.\n");

                if (resolverSenhaLaboratorio(180) == 1) {

                    printf("\nSENHA CORRETA!\n");
                    printf("ACESSO CONFIRMADO!\n");

                    printf("\nO sistema de contencao esta sendo desativado...\n");
                    printf("As luzes vermelhas comecam a piscar.\n");
                    printf("O liquido dos recipientes para de circular.\n");
                    printf("\nSISTEMA DE CONTENCAO DESATIVADO!\n");

                    enigmas[2].resolvido = true;

                    printf("\nVoce retorna a passagem secreta.\n");
                    printf("E ve Jailson.\n");

                    puts("\nJailson: Voce conseguiu..."
                        "\n\nRobson: O sistema foi desativado. Precisamos sair daqui!"
                        "\n\nJailson: Augusto nao vai deixar isso acontecer."
                        "\n\nRobson: Entao vamos acabar com isso agora."

                        "\nRobson e Jailson atravessam a passagem secreta e seguem em direcao a sala principal."

                        "\n\nRobson: Jailson! Conseguimos!"
                        "\n\nJailson: Eu sabia que voce conseguiria..."

                        "\n\nOs dois seguem em direcao aos antigos galpoes."
                        "\nFinalmente conseguem atravessar o portao da fazenda."

                        "\n\nDepois de dois anos, Jailson esta livre."
                        "\nRobson carrega documentos que comprovam os experimentos."

                        "\n\nEntretanto, um ultimo alarme ecoa ao longe."
                        "\nRobson olha para tras."

                        "\nNa janela da casa principal, uma silhueta observa os dois."

                        "\n\nAUGUSTO AINDA ESTA VIVO."

                        "\n\n===================================="
                        "\n VOCE ESCAPOU DA FAZENDA MENDES!"
                        "\n===================================="
                    );

                    jogador->localAtual = 8;
                }
                else {
                    printf("\nO TEMPO ACABOU!\n");
                    printf("Um alarme dispara por todo o laboratorio.\n");
                    printf("Voce escuta passos se aproximando.\n");
                    printf("\nAugusto: VOCE NAO DEVERIA TER DESCOBERTO ISSO!\n");
                    printf("\nGAME OVER!\n");

                    jogador->vida = 0;
                }
            }
        }

        // VOLTAR AO QUARTO
        else if (strcmp(comando, "IR QUARTO") == 0) {

            printf("\nVoce retorna pela passagem secreta.\n");
            jogador->localAtual = 6;
            mostrarAmbiente(jogador->localAtual, ambientes);
        }

        // COMANDOS GERAIS
        else if (strcmp(comando, "DICA") == 0 ||
                 strcmp(comando, "AJUDA") == 0 ||
                 strcmp(comando, "VER") == 0 ||
                 strcmp(comando, "OLHAR") == 0 ||
                 strcmp(comando, "USAR CURA") == 0 ||
                 strcmp(comando, "INVENTARIO") == 0 ||
                 strcmp(comando, "SALVAR") == 0 ||
                 strcmp(comando, "CARREGAR") == 0 ||
                 strncmp(comando, "ENCONTRAR ", 10) == 0) {
        }

        else {
            printf("\nComando invalido!\n");
        }

        ambientes[7].visitado = true;
    }
}
 
void limparBuffer() { //Ela limpa o que ficou “sobrando” depois que o jogador digita algo, evitando que essas sobras atrapalhem o próximo comando do jogo.
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
 
void mostrarTitulo() {
    puts("                                                                                                                     \n"
         "#####  ###   ###   ####    ####   ###     #####  ###  ##### ##### #   # ####   ###     #   # ##### #   # ####  #####  ####\n"
         "#     #     #   # #        #   # #   #    #     #   #    #  #     ##  # #   # #   #    ## ## #     ##  # #   # #     #    \n"
         "####  #     #   #  ###     #   # #####    ####  #####   #   ####  # # # #   # #####    # # # ####  # # # #   # ####   ### \n"
         "#     #     #   #     #    #   # #   #    #     #   #  #    #     #  ## #   # #   #    #   # #     #  ## #   # #         #\n"
         "#####  ###   ###  ####     ####  #   #    #     #   # ##### ##### #   # ####  #   #    #   # ##### #   # ####  ##### #### \n"
         "\n\n\n"
         "####  #   #      ###  ###  #   #\n"
         "#   #  # #  #     #  #   # ##  #\n"
         "####    #         #  ##### # # #\n"
         "#   #   #   #     #  #   # #  ##\n"
         "####    #        ### #   # #   #\n"
         "\n\n"
         "Se ficar em duvida digite 'DICA'\n"
         "Se quiser olhar em volta digite 'OLHAR'\n"
         "Se quiser um guia dos comandos digite 'AJUDA'"
        );
}
 
void mostrarCarta() {
    puts("\n"
         "+--------------------------------------------------+\n"
         "|                                                  |\n"
         "|                 CARTA DE JAILSON                 |\n"
         "|                                                  |\n"
         "| Robson,                                          |\n"
         "|                                                  |\n"
         "| Se voce esta lendo isso, ainda estou vivo.       |\n"
         "| Estou preso na Fazenda Mendes.                   |\n"
         "|                                                  |\n"
         "| A familia nao e mais a mesma.                    |\n"
         "| Existe alguma coisa crescendo dentro deles.      |\n"
         "|                                                  |\n"
         "| O velho Augusto me trancou em um lugar secreto.  |\n"
         "| Ele diz que estou doente, mas eu sei a verdade.  |\n"
         "|                                                  |\n"
         "| Existe um laboratorio debaixo da casa.           |\n"
         "| Foi la que tudo comecou.                         |\n"
         "|                                                  |\n"
         "| Se vier me procurar, tome cuidado.               |\n"
         "| Os alarmes atraem alguma coisa.                  |\n"
         "|                                                  |\n"
         "| Procure o retrato da familia na sala.            |\n"
         "|                                                  |\n"
         "| E Robson...                                      |\n"
         "| Se ouvir alguem chamando meu nome, nao responda. |\n"
         "|                                                  |\n"
         "|                         Seu amigo, Jailson       |\n"
         "+--------------------------------------------------+\n"
        );
}
 
void MostrarPrologo() {
    puts(
        "\n====================================\n"
        "              PROLOGO                 \n"
        "======================================\n"
        "\n"
        "\nHa dois anos, Jailson desapareceu misteriosamente.\n"
        "Ele havia ido ate a Fazenda Mendes para realizar\n"
        "um servico na propriedade vizinha.\n"
        "\nDesde entao, Robson nunca mais teve noticias do amigo.\n"
        "Ate que, em uma tarde chuvosa, uma carta chegou...\n"
        "\nPressione ENTER para continuar..."
    );
    getchar();
    mostrarCarta();
 
    puts("\nPressione ENTER para continuar...");
    getchar();
 
    puts(
        "\nRobson decide ir ate a Fazenda Mendes procurar Jailson.\n"
        "Ao anoitecer, ele chega diante do portao da propriedade.\n"
        "\n"
        "Pressione ENTER para continuar...");
    getchar();

    Ajuda();
}

void iniciarJogo(struct Player *jogador, struct Ambiente ambientes[]) {

    //QUINTAL
    ambientes[0].id = 0;
    strcpy(ambientes[0].nome,"QUINTAL");
    strcpy(ambientes[0].descricao,
        "\nVoce esta no quintal da Fazenda Mendes.\n"
        "A casa principal esta diante de voce.\n"
        "Uma janela tem a luz acessa, mas fraca.\n"
        "Uma arvore antiga se encontra ao lado da casa.\n"
        "E uma caixa de ferramenta do outro lado.\n"
        );
    strcpy(ambientes[0].arteASCII,
           "                                 /\\\\\n"
           "                                /**\\\\\n"
           "               /\\             /****\\\\\n"
           "              /  \\           /******\\\\\n"
           "         ____/____\\____     /********\\\\\n"
           "         |  []    []  |          ||\n"
           "   _     |     __     |          ||\n"
           "  |_|    |____|__|____|          ||\n"
           "    _____________________________\n"
          );
    ambientes[0].saidas[0] = 1;
    ambientes[0].saidas[1] = -1;
    ambientes[0].saidas[2] = -1;
    ambientes[0].saidas[3] = -1;
    ambientes[0].visitado = true;
    ambientes[0].bloqueado = false;

    //SALA PRINCIPAL
    ambientes[1].id = 1;
    strcpy(ambientes[1].nome,"Sala principal");
    strcpy(ambientes[1].descricao,
        "\nVoce esta na Sala Principal da Casa.\n"
        "No interior, o ambiente parece ter sido abandonado às pressas.\n"
        "Na sua frente uma mesa de jantar permanece posta.\n"
        "A sua esquerda uma comoda coberta de poeira, e a sua direita um armario tambem empoeirado\n"
        "O armario parece estar destrancado.\n"
        "Manchas de uma substância escura se espalham pelas paredes.(elas podem ser examinadas)\n"
        "No canto esquerdo da mesa, tem uma porta que leva a cozinha e um corredor a frente.\n"
        );
    strcpy(ambientes[1].arteASCII,
        "|   _______ [porta]     ____              |\n"
        "|   |     |             |   | [corredor]  |\n"
        "|   |     |             |   |    ______ _ |\n"
        "|__  _   @|                   |____|  |   |\n"
        "| | . |   |   ____________    |____|  |   |\n"
        "| | . |   |    |        |     |    |  |   |\n"
    );
    ambientes[1].saidas[0] = 3;
    ambientes[1].saidas[1] = 0;
    ambientes[1].saidas[2] = 2;
    ambientes[1].saidas[3] = -1;
    ambientes[1].visitado = false;
    ambientes[1].bloqueado = false;

    //COZINHA
    ambientes[2].id = 2;
    strcpy(ambientes[2].nome,"Cozinha");
    strcpy(ambientes[2].descricao,
        "\nVoce esta na cozinha.\n"
        "O ambiente esta completamente desorganizado.\n"
        "Uma geladeira antiga se encontra no canto.\n"
        "Existe uma pia com uma substancia escura.\n"
        "Uma mesa possui restos de comida e alguns papeis.\n"
        "Um armario permanece parcialmente aberto.\n"
        "Um fogao antigo esta encostado na parede.\n"
    );
    strcpy(ambientes[2].arteASCII,
    "|    _______[GELADEIRA] _   [PIA]     [ARMARIO]              |\n"
    "|   |       | |        |\\\\          _______                |\n"
    "|   |       | |    __m || m ____     |    |__|               |\n"
    "|   |      .| |   /  (_____)   /     |    |__|    [MESA]     |\n"
    "|   |       | |  /____________/      |  . |__| _____________ |\n"
    "    |_______|/                       |    |  |  |         |  |\n"
    );
    ambientes[2].saidas[0] = 1;
    ambientes[2].saidas[1] = -1;
    ambientes[2].saidas[2] = -1;
    ambientes[2].saidas[3] = -1;
    ambientes[2].visitado = false;
    ambientes[2].bloqueado = false;

    //CORREDOR
    ambientes[3].id = 3;
    strcpy(ambientes[3].nome,"Corredor");
    strcpy(ambientes[3].descricao,
        "\nVoce esta no corredor.\n"
        "Na sua esquerda tem uma porta que leva ao banheiro.\n"
        "Na sua direita outra porta, que leva a biblioteca.\n"
        "E no fim do corredor, esta o quarto de Augusto.\n"
    );
    strcpy(ambientes[3].arteASCII,"x"
        " ___________________________________________  \n"
        "/              |__|                         \\  \n"
        "|       ___    |__|                ___       | \n"
        "|      |   |   |__|      __       |   |      | \n"
        "|      |   |   |__|     |  |      |   |      | \n" 
        "|      |@  |   |__|     |. |      |  @|      | \n"
        "|      |   |   |  |     |  |      |   |      | \n"
    );
    ambientes[3].saidas[0] = 1;
    ambientes[3].saidas[1] = 4;
    ambientes[3].saidas[2] = 5;
    ambientes[3].saidas[3] = 6;
    ambientes[3].visitado = false;
    ambientes[3].bloqueado = false;

    //BIBLIOTECA
    ambientes[4].id = 4;
    strcpy(ambientes[4].nome,"Biblioteca");
    strcpy(ambientes[4].descricao,
    "\nVoce esta na Biblioteca da Fazenda Mendes.\n"
    "O ambiente e amplo, silencioso e coberto por uma espessa camada de poeira.\n"
    "Diversas estantes repletas de livros ocupam as paredes.\n"
    "No centro da sala, uma mesa sustenta varios documentos e relatorios.\n"
    "Alguns livros parecem estar fora do lugar, principalmente em uma das estantes.\n"
    "Talvez seja interessante examinar a mesa, os documentos e as estantes.\n"
    "Pode haver algo importante escondido neste lugar.");
    strcpy(ambientes[4].arteASCII,
        " ____________    ___________   ____________         \n"
        "|_____|______|  |___________| |____________|       \n"
        "|_____|______|  |___________| |____________|       \n"
        "|_____|______|  |___________| |____________|       \n"
        "|_____|______|  |___________| |____________|       \n"
        "|_____|______|  |___________| |____________|       \n"
        "|_____|______|  |___________| |____________|       \n"
    );
    ambientes[4].saidas[0] = 3;
    ambientes[4].saidas[1] = -1;
    ambientes[4].saidas[2] = -1;
    ambientes[4].saidas[3] = -1;
    ambientes[4].visitado = false;
    ambientes[4].bloqueado = false;

    //BANHEIRO
    ambientes[5].id = 5;
    strcpy(ambientes[5].nome,"Banheiro");
    strcpy(ambientes[5].descricao,
        "\nVoce esta no banheiro da Fazenda Mendes.\n"
        "O ambiente e pequeno, umido e mal iluminado.\n"
        "Um espelho antigo esta pendurado acima da pia.\n"
        "A torneira apresenta sinais de ferrugem.\n"
        "Ao lado da parede existe um duto de ventilacao.\n"
        "O interior do duto parece estar completamente escuro.\n"
        "Talvez seja interessante investigar a pia, o espelho e o duto."
    );
    strcpy(ambientes[5].arteASCII,
        "       ______________________\n"
        "      |       ______         |\n"
        "      |      |      |    ____|\n"
        "      |      |ESPELHO|  |    | |\n"
        "      |      |______|  |DUTO| |\n"
        "      |         O       |____| |\n"
        "      |       __|__            |\n"
        "      |      |     |           |\n"
        "      |______|_____|___________|\n"
    );
    ambientes[5].saidas[0] = 3;
    ambientes[5].saidas[1] = -1;
    ambientes[5].saidas[2] = -1;
    ambientes[5].saidas[3] = -1;
    ambientes[5].visitado = false;
    ambientes[5].bloqueado = false;

    //QUARTO
    ambientes[6].id = 6;
    strcpy(ambientes[6].nome,"Quarto do Augusto");
    strcpy(ambientes[6].descricao,
    "\nVoce esta no quarto principal de Augusto Mendes.\n"
    "O ambiente esta desorganizado e apresenta sinais de abandono.\n"
    "Uma cama antiga ocupa o centro do quarto.\n"
    "Ao lado dela existe um criado-mudo com uma gaveta.\n"
    "Um calendario esta pendurado na parede.\n"
    "Um grande armario ocupa o canto do ambiente.\n"
    "Talvez seja interessante investigar os objetos e procurar pistas."
    );
    strcpy(ambientes[6].arteASCII,
    "\n"
    "  +--------------------------------------------------+\n"
    "  |                                                  |\n"
    "  |       _____________       __________             |\n"
    "  |      |             |     | JUL 2024 |            |\n"
    "  |      | CALENDARIO  |     | 23  (X)  |            |\n"
    "  |      |_____________|     |__________|            |\n"
    "  |                                                  |\n"
    "  |       .  .  .                                    |\n"
    "  |      .  MANCHAS ESCURAS NA PAREDE                 |\n"
    "  |       .  .  .                                    |\n"
    "  |                                                  |\n"
    "  |    ______________________       _________       |\n"
    "  |   |                      |     |         |      |\n"
    "  |   |      CAMA            |     | CRIADO  |      |\n"
    "  |   |                      |     |  MUDO   |      |\n"
    "  |   |______________________|     |_________|      |\n"
    "  |                                                  |\n"
    "  |                         _____________            |\n"
    "  |                        |             |           |\n"
    "  |                        |    PORTA    |           |\n"
    "  |                        |_____________|           |\n"
    "  +--------------------------------------------------+\n");
    ambientes[6].saidas[0] = 3;
    ambientes[6].saidas[1] = 7;
    ambientes[6].saidas[2] = -1;
    ambientes[6].saidas[3] = -1;
    ambientes[6].visitado = false;
    ambientes[6].bloqueado = false;

    //LABORATÓRIO
    ambientes[7].id = 7;
    strcpy(ambientes[7].nome, "Laboratorio");
    strcpy(ambientes[7].descricao,
        "\nVoce esta no laboratorio subterraneo da Fazenda Mendes.\n"
        "O ambiente e amplo, frio e completamente abandonado.\n"
        "Equipamentos medicos estao espalhados pelas bancadas.\n"
        "Alguns recipientes quebrados contem uma substancia escura.\n"
        "As paredes apresentam grandes estruturas semelhantes a fungos.\n"
        "No fundo do laboratorio existe um terminal de emergencia.\n"
        "Um monitor exibe informacoes sobre o Composto M-13.\n"
        "Talvez seja interessante investigar os documentos e equipamentos."
    );

    strcpy(ambientes[7].arteASCII,
        " ______________________________________________\n"
        "|                                              |\n"
        "|  [FRASCOS]        [BANCADA]       [MONITOR]  |\n"
        "|   __  __          __________      ________   |\n"
        "|  |  ||  |        |          |    |        |  |\n"
        "|  |__||__|        |__________|    |  M-13  |  |\n"
        "|                                              |\n"
        "|       __________________________             |\n"
        "|      |                          |            |\n"
        "|      |    TERMINAL DE           |            |\n"
        "|      |    EMERGENCIA            |            |\n"
        "|      |__________________________|            |\n"
        "|______________________________________________|\n"
    );

    ambientes[7].saidas[0] = 6;
    ambientes[7].saidas[1] = -1;
    ambientes[7].saidas[2] = -1;
    ambientes[7].saidas[3] = -1;
    ambientes[7].visitado = false;
    ambientes[7].bloqueado = false;

    strcpy(jogador->nome, "Robson");
    jogador->vida = 80;
    jogador->localAtual = 0;
    jogador->qtd_itens = 0;
    
    MostrarPrologo();
    mostrarAmbiente(jogador->localAtual, ambientes);
}

int main() {

    struct Player jogador;
    struct Ambiente ambientes[8];
    struct Item itens[4];
    
    itens[0].id = 0;
    strcpy(itens[0].nome, "Chave Principal");
    strcpy(itens[0].descricao, "Pode ser utilizada para abrir a porta principal");
    itens[0].coletado = false;
    itens[0].utilizado = false;

    itens[1].id = 1;
    strcpy(itens[1].nome, "Chave Enferrujada");
    strcpy(itens[1].descricao, "Talvez possa abrir alguma cela");
    itens[1].coletado = false;
    itens[1].utilizado = false;

    itens[2].id = 2;
    strcpy(itens[2].nome, "Equipamento Médico");
    strcpy(itens[2].descricao, "Pode ser utilizada para curar sua vida (Digite: USAR CURA)");
    itens[2].coletado = false;
    itens[2].utilizado = false;

    itens[3].id = 3;
    strcpy(itens[3].nome, "Cartao de acesso");
    strcpy(itens[3].descricao, "Pode ser utilizado para abrir o laboratorio");
    itens[3].coletado = false;
    itens[3].utilizado = false;

    struct Enigma enigmas[3];

    enigmas[0].id = 0;
    enigmas[0].resolvido = false;

    enigmas[1].id = 1;
    enigmas[1].resolvido = false;

    enigmas[2].id = 2;
    enigmas[2].resolvido = false;

    int comecar = 0;
    do {
        printf("Digite 1 para comecar o jogo: ");
        scanf("%d", &comecar);
        limparBuffer();

    } while(comecar != 1);

    mostrarTitulo();
    iniciarJogo(&jogador, ambientes); 

    while (jogador.vida > 0 && jogador.localAtual != 8) {
        if (jogador.localAtual == 0) {
            jogarQuintal(&jogador, ambientes, itens, enigmas);
        }
        else if (jogador.localAtual == 1) {
            jogarSala(&jogador, ambientes, itens, enigmas);
        }
        else if (jogador.localAtual == 2) {
            jogarCozinha(&jogador, ambientes, itens, enigmas);
        }
        else if (jogador.localAtual == 3) {
            jogarCorredor(&jogador, ambientes, itens, enigmas);
        }
        else if (jogador.localAtual == 4) {
            jogarBiblioteca(&jogador, ambientes, itens, enigmas);
        }
        else if (jogador.localAtual == 5) {
            jogarBanheiro(&jogador, ambientes, itens, enigmas);
        }
        else if (jogador.localAtual == 6) {
            jogarQuarto(&jogador, ambientes, itens, enigmas);
        }
        else if (jogador.localAtual == 7) {
            jogarLaboratorio(&jogador, ambientes, itens, enigmas);
        }
    }

    return 0;
}
