#include <stdio.h>
#include <stdlib.h>
#include <time.h> 
#include <string.h>
#include <Windows.h> //blioteca nescessaria para funçao sleep 

#define LINHAS 4
#define COLUNAS 4
#define MAX_TENTATIVAS 20

struct Jogador {
    char nome[50];
    int tentativas;
};

											// Funções de ranking  e arquivos 
void salvarRanking(struct Jogador jogador) {
    FILE *arquivo = fopen("ranking.txt", "a+"); // modo append (a)  abre e cria o arquivo

    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        return;													//conseguir resolver sobre o txt, ele so sera gerado apos uma partida ser concluida, antes disso ele nao sera criado
    }

    fprintf(arquivo, "%s | %i \n", jogador.nome, jogador.tentativas); //quero tentar colocar o tempo que ele levou, ou ate msm a data 
    fclose(arquivo);
}

int carregarRanking(struct Jogador ranking[], int max) {
    FILE *arquivo = fopen("ranking.txt", "r"); //modo read (r) leitura
    int total = 0;

    if (arquivo == NULL) {
        return 0;
    }

    while (fscanf(arquivo, "%49[^|]|%i\n", ranking[total].nome, &ranking[total].tentativas) == 2) {
        total++;
        if (total >= max) break;
    }

    fclose(arquivo);
    return total;
}

void ordenarRanking(struct Jogador ranking[], int total) { //bubble sort (NAO MEXER NESSA FUNÇAO)
    struct Jogador temp;
    for (int i = 0; i < total - 1; i++) {
        for (int j = 0; j < total - 1 - i; j++) {
            if (ranking[j].tentativas > ranking[j + 1].tentativas) {
                temp = ranking[j];
                ranking[j] = ranking[j + 1];
                ranking[j + 1] = temp;
            }
        }
    }
}

void exibirRanking(struct Jogador ranking[], int total) { //Funçao usada no menu,tentar add medalhas para top3
    int limit;
					//isso aqui define quantas pessoas vao aparecer no rank, armegue 
    if (total > 5) {
        limit = 5;
    } else {
        limit = total;
    }

    printf("\n========== RANKING - TOP 5 ==========\n");

    if (total == 0) {
        printf("Nenhuma pontuacao registrada ainda.\n");
    } else {
        for (int i = 0; i < limit; i++) {
            printf("%iº lugar: %s - %i tentativas\n",
                   i + 1,
                   ranking[i].nome,
                   ranking[i].tentativas);
        }
    }

    printf("=====================================\n");
}


// Funções do jogo
void inicializarTabuleiroReal(char tabuleiro[LINHAS][COLUNAS]) { //e
    char pares[LINHAS * COLUNAS] = {'A','A','B','B','C','C','D','D','E','E','F','F','G','G','H','H'}; //toda vez que a gnt for mudar o tamanho do tabuleiro 
    								//tem que mexer nisso manualmente, tentar ve algum jeito pra ele ser possivel alterar automaticamente
			//pensei na seguinte forma de mudar isso, fazer if elfe para a quantidade de par
			// if char pares[16] = {'A','A','B','B','C','C','D','D','E','E','F','F','G','G','H','H'};
			//if char pares[8] = {'A','A','B','B','C','C','D','D'};
			// se for seguir isso a gnt faz uma funçao separada pra nao bagunçar essa 										
										
										
    // Algoritmo Fisher-Yates pra embraralha as posiçoes na matriz
    for (int i = LINHAS * COLUNAS - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char temp = pares[i];
        pares[i] = pares[j];
        pares[j] = temp;
    }

    int k = 0; // Fisher yates deixa tudo como um  vetor (reto) isso aqui faz ele ficar em uma matriz do tamanho do define
    for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
            tabuleiro[i][j] = pares[k++];
        }
    }
}

void inicializarTabuleiroVisivel(char tabuleiro[LINHAS][COLUNAS]) {
    for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
            tabuleiro[i][j] = 'X'; // ta colocando um x em cada posicaço da matriz em frente as cartas, assim escondendo cada posicaço, dps a gnt so faz tirar esse X nas jogadas
        }
    }
}

void mostrarTabuleiro(char tabuleiro[LINHAS][COLUNAS]) {      
    printf("\n    1  2  3  4\n"); //está setada para 4 colunas na linha de cabeçalhos, agora se COLUNAS mudar, a string com 1 2 3 4 precisaria ser gerada dinamicamente.
    printf("   ------------\n"); // soluçoes?

    for (int i = 0; i < LINHAS; i++) {
        printf("%i | ", i + 1);
        for (int j = 0; j < COLUNAS; j++) {
            printf("%c  ", tabuleiro[i][j]);
        }
        printf("\n");
    }
}

void jogarUmaRodada(char tabuleiroReal[LINHAS][COLUNAS], 
                    char tabuleiroVisivel[LINHAS][COLUNAS])  // dividir funçao
{
    int l1, c1, l2, c2;

    // Validar a primeira carta	
    do {
        printf("\nEscolha a primeira carta (linha e coluna): ");
        scanf("%i %i", &l1, &c1);

        if (l1 < 1 || l1 > LINHAS || c1 < 1 || c1 > COLUNAS) { //impede de escolher fora do limite 
            printf("Posicao invalida. A linha deve ser entre 1 e %i e a coluna entre 1 e %i.\n", LINHAS, COLUNAS);
        }
        else if (tabuleiroVisivel[l1 - 1][c1 - 1] != 'X') { //impede de escolher uma  carta que ja foi mostrada
            printf("Essa carta ja foi revelada. Escolha outra.\n");
        }
    } while (l1 < 1 || l1 > LINHAS || c1 < 1 || c1 > COLUNAS || tabuleiroVisivel[l1 - 1][c1 - 1] != 'X');

    // Validar a segunda carta
    do {
        printf("Escolha a segunda carta (linha e coluna): ");
        scanf("%i %i", &l2, &c2);

        if (l2 < 1 || l2 > LINHAS || c2 < 1 || c2 > COLUNAS) { //impede de escolher fora do limite 
            printf("Posicao invalida. A linha deve ser entre 1 e %i e a coluna entre 1 e %i.\n", LINHAS, COLUNAS);
        }
        else if (tabuleiroVisivel[l2 - 1][c2 - 1] != 'X') { //impede de escolher uma  carta que ja foi mostrada
            printf("Essa carta ja foi revelada. Escolha outra.\n");
        }
        else if (l1 == l2 && c1 == c2) { //impede de fazer a mesm jogada 
            printf("Voce nao pode escolher a mesma carta duas vezes. Escolha uma carta diferente.\n");
        }
    } while (l2 < 1 || l2 > LINHAS || c2 < 1 || c2 > COLUNAS || tabuleiroVisivel[l2 - 1][c2 - 1] != 'X' || (l1 == l2 && c1 == c2));

    // Revelar cartas
    tabuleiroVisivel[l1 - 1][c1 - 1] = tabuleiroReal[l1 - 1][c1 - 1]; // isso aqui faz que a escolha seja aceita no vetor (começa pelo 0) aqui subtrai um de cada escolha
    tabuleiroVisivel[l2 - 1][c2 - 1] = tabuleiroReal[l2 - 1][c2 - 1]; // assim a gnt nao precisa pedir posiçao 0, so pedir posiçao 1, vai subtrair 1 e vai ler como 0 no codigo

    printf("\nSua jogada:\n");
    mostrarTabuleiro(tabuleiroVisivel);

    // Verificar se são iguais
    if (tabuleiroReal[l1 - 1][c1 - 1] == tabuleiroReal[l2 - 1][c2 - 1]) {
        printf("\n*** PAR ENCONTRADO! ***\n");
    } else {
        printf("\n*** AS CARTAS SAO DIFERENTES! ***\n");
        
        // Esconder novamente
        tabuleiroVisivel[l1 - 1][c1 - 1] = 'X';
        tabuleiroVisivel[l2 - 1][c2 - 1] = 'X';
    }
}

int verificarFimDeJogo(char tabuleiroVisivel[LINHAS][COLUNAS]) {
    for (int i = 0; i < LINHAS; i++) {  
        for (int j = 0; j < COLUNAS; j++) {
            if (tabuleiroVisivel[i][j] == 'X') { // verifica se ainda tem algum x na matriz, se tiver retorna 0, senao 1(vitoria)
                return 0;
            }
        }
    }
    return 1;
}

int jogarPartida() { //isso tava na main, joguei para essa funçao por conta do menu
    char tabuleiroReal[LINHAS][COLUNAS];
    char tabuleiroVisivel[LINHAS][COLUNAS];
    int jogadas = 0;

    inicializarTabuleiroReal(tabuleiroReal);
    inicializarTabuleiroVisivel(tabuleiroVisivel);

    printf("\n========================================\n");
    printf("        INICIANDO NOVA PARTIDA!\n");
    printf("   Voce tem %i tentativas para vencer!\n", MAX_TENTATIVAS);
    printf("========================================\n");

    while (!verificarFimDeJogo(tabuleiroVisivel) && jogadas < MAX_TENTATIVAS) {
        printf("\n--- Tentativa %i de %i ---\n", jogadas + 1, MAX_TENTATIVAS);
        mostrarTabuleiro(tabuleiroVisivel);
        jogarUmaRodada(tabuleiroReal, tabuleiroVisivel);
        jogadas++;
        Sleep (5000);
        limparTela(1);
		
		printf("\nPressione ENTER para continuar...");
        getchar(); // Limpa o buffer do scanf anterior
        getchar(); // Aguarda o ENTER do usuário
    }

    // Verificar se venceu ou perdeu
    if (verificarFimDeJogo(tabuleiroVisivel)) {
        // VITÓRIA
        printf("\n========================================\n");
        printf("    PARABENS! VOCE VENCEU!\n");
        printf("    Total de tentativas: %i\n", jogadas);
        printf("========================================\n");
        mostrarTabuleiro(tabuleiroVisivel);
        return jogadas;
    } else {
        // DERROTA
        printf("\n========================================\n");
        printf("        GAME OVER!\n");
        printf("   Voce esgotou suas %i tentativas!\n", MAX_TENTATIVAS);
        printf("========================================\n");
        
        // Revelar o tabuleiro completo
        printf("\nTabuleiro completo era:\n");
        for (int i = 0; i < LINHAS; i++) {
            for (int j = 0; j < COLUNAS; j++) {
                tabuleiroVisivel[i][j] = tabuleiroReal[i][j];
            }
        }
        mostrarTabuleiro(tabuleiroVisivel);
        
        return -1; // Retorna -1 para indicar derrota
    }
}

void limparTela() { //funçao generica para liumpar tela
    system("cls");
}


int main() {
    srand(time(NULL));

    struct Jogador ranking[100];
    struct Jogador jogador;
    int totalRanking;
    int opcaoMenu;

    // Exibir ranking inicial
    totalRanking = carregarRanking(ranking, 100);
    ordenarRanking(ranking, totalRanking);
    
    printf("\n========================================\n");
    printf("      BEM-VINDO AO JOGO DA MEMORIA!\n");
    printf("========================================\n");
    
    exibirRanking(ranking, totalRanking);
    
    printf("\nPressione ENTER para continuar...");
    getchar();

    // Loop principal do menu
    do {
        limparTela();
        
        printf("\n========================================\n");
        printf("         JOGO DA MEMORIA - MENU\n");
        printf("========================================\n");
        printf("1 - Jogar\n");
        printf("2 - Ver ranking\n");
        printf("3 - Como Jogar\n");
        printf("4 - Sair\n");
        printf("========================================\n");
        printf("Escolha uma opcao: ");
        scanf("%i", &opcaoMenu);
        getchar(); // Limpar buffer após scanf

        switch (opcaoMenu) {
            case 1:
                limparTela();
                
                // Pedir nome do jogador
                printf("\n========================================\n");
                printf("Digite seu nome: ");
                fgets(jogador.nome, 50, stdin);
                jogador.nome[strcspn(jogador.nome, "\n")] = '\0';

                // Jogar partida
                jogador.tentativas = jogarPartida();
                
                // Salvar no ranking APENAS se venceu
                if (jogador.tentativas > 0) {
                    salvarRanking(jogador);
                    
                    // Atualizar e mostrar ranking
                    totalRanking = carregarRanking(ranking, 10);
                    ordenarRanking(ranking, totalRanking);
                    printf("\n*** Sua pontuacao foi salva no ranking! ***\n");
                    exibirRanking(ranking, totalRanking);
                } else {
                    printf("\n*** Pontuacao nao salva (jogo nao concluido). ***\n");
                }

                printf("\nPressione ENTER para voltar ao menu...");
                getchar();
                break;

            case 2:
                limparTela();
                
                // Carregar e exibir ranking
                totalRanking = carregarRanking(ranking, 100);
                ordenarRanking(ranking, totalRanking);
                exibirRanking(ranking, totalRanking);

                printf("\nPressione ENTER para voltar ao menu...");
                getchar(); 
                break;

			case 3:
		    limparTela();
		    
		    printf("\n========================================\n");
		    printf("           COMO JOGAR\n");
		    printf("========================================\n\n");
		    
		    printf("OBJETIVO:\n");
		    printf("Encontre todos os pares de cartas no\n");
		    printf("menor numero de tentativas!\n\n");
		    
		    printf("REGRAS:\n");
		    printf("1. Escolha 2 cartas por rodada\n");
		    printf("2. Digite: LINHA COLUNA (ex: 1 2)\n");
		    printf("3. Se iguais: ficam reveladas\n");
		    printf("4. Se diferentes: voltam a ficar ocultas\n\n");
		    
		    printf("Exemplo de tabuleiro:\n");
		    printf("    1  2  3  4\n");
		    printf("   ------------\n");
		    printf("1 | X  X  X  X\n");
		    printf("2 | X  X  X  X\n\n");
		    
		    printf("DICA: Memorize as cartas reveladas!\n\n");
		    
		    printf("========================================\n");
		    printf("Pressione ENTER para voltar ao menu...");
		    getchar();
		    break;
			case 4:
                printf("\n========================================\n");
                printf("   Obrigado por jogar! Ate a proxima!\n");
                printf("========================================\n");
                break;
            default:
                printf("\nOpcao invalida! Tente novamente.\n");
                printf("Pressione ENTER para continuar...");
                getchar();
                break;
        }

    } while (opcaoMenu != 4);

    return 0;
}