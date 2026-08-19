// ---------------------------------------------------------------------------------
// JOGO DE OPERAÇÕES MATEMÁTICAS - MATH GAME
// Criado por gitkkelvin01
//
// OBJETIVO DO PROGRAMA:
// - Criar um jogo interativo em C no qual o usuário pode cadastrar
// jogadores. Cada jogador recebe um número aleatório e uma operação
// matemática aleatória. O resultado final é utilizado para determinar
// o vencedor.
//
// PRINCIPAIS CONCEITOS PRATICADOS:
//
// 1. STRUCT
//    Utilizada para organizar os dados de cada jogador e também
//    armazenar informações do histórico das partidas.
//
// 2. TYPEDEF
//    Utilizado para criar nomes mais simples para as structs,
//    permitindo utilizar "Player" e "MatchHistory".
//
// 3. ENUM
//    Utilizado para representar as opções do menu através de
//    constantes nomeadas.
//
// 4. VETORES
//    Utilizados para armazenar vários jogadores e várias partidas
//    no histórico.
//
// 5. VARIÁVEIS GLOBAIS
//    Utilizadas para manter informações compartilhadas entre
//    diferentes funções, como totalPlayers e matchCount.
//
// 6. FUNÇÕES
//    O programa foi dividido em várias funções para separar
//    responsabilidades e facilitar a organização do código.
//
// 7. NÚMEROS PSEUDOALEATÓRIOS
//    rand() e srand() são utilizados para gerar números e escolher
//    operações de forma pseudoaleatória.
//
// 8. STRINGS
//    strcpy(), strcmp(), scanf() e tolower() são utilizados para
//    manipulação e validação de textos.
//
// 9. VALIDAÇÃO DE ENTRADA
//    O programa verifica entradas inválidas para evitar que o
//    fluxo principal seja interrompido.
//
// 10. DEBUG
//     Foi criada uma função própria utilizando stdarg.h para permitir
//     mensagens de depuração opcionais através do parâmetro --debug.
//
// 11. COMPATIBILIDADE ENTRE SISTEMAS
//     O código utiliza diretivas de pré-processador para adaptar
//     a função de espera entre Windows, Linux e macOS.
//
// 12. HISTÓRICO
//     Os resultados das partidas são armazenados em um vetor de
//     MatchHistory para permitir consultar partidas anteriores.
//
// OBSERVAÇÃO GERAL:
// - Este projeto foi utilizado para praticar a integração de vários
// conceitos de C em um único programa, principalmente structs,
// vetores, funções, enum, strings, validação de entrada,
// números pseudoaleatórios e organização modular do código.
// ---------------------------------------------------------------------------------
#include <stdio.h> // Biblioteca que fornece printf(); scanf() e getchar()
#include <stdlib.h> // Biblioteca que fornece rand(); srand(); system("cls") e EXIT_SUCCESS
#include <time.h> // Biblioteca que fornece o time(NULL) usado uma vez dentro de srand(time(NULL))
#include <string.h> // Biblioteca que fornece strcpy() para copiar strings e strcmp para comparar strings
#include <ctype.h> // Biblioteca que fornece tolower() usada dentro do laço for em confirmAction
#include <stdarg.h>// Permite que debugLog() receba diferentes tipos de informação.

// --- BLOCO MULTIPLATAFORMA PARA O SLEEP --- //
#if defined(_WIN32) || defined(_WIN64)
    #include <windows.h> // Biblioteca que fornece Sleep()
    // Windows continua usando Sleep() recebendo milissegundos nativamente
    #define my_sleep(ms) Sleep(ms)
#elif defined(__unix__) || defined(__APPLE__) || defined(__MACH__)
    #include <unistd.h>
    // Linux/macOS usam usleep() que recebe microssegundos (1 ms = 1000 us)
    #define my_sleep(ms) usleep((useconds_t)((ms) * 1000))
#else
    #error "Sistema operacional não suportado para a função de sleep."
#endif
// ------------------------------------------ //

// FUNÇÕES AUXILIARES //
void waitEnter();
void clearBuffer();
void restartGame();
void clearScreen();
int errorEntry();
int confirmAction(const char message[]);
void debugLog(const char format[], ...);

// GERENCIAMENTO DE JOGADORES //
void createPlayers(); // Criar jogadores
void showPlayers(); // Mostrar jogadores
void calculateResults(); // Calcular os resultados
void showWinner(); // Mostrar o vencedor da partida
void showMatchHistory(); // Exibir os vencedores

#define MAX_PLAYERS 6

// typedef struct para as operações
typedef struct {
	char nome[50];
	int numero;
	char operacao;
	int valorOperacao;
	int resultado;
} Player;

// typedef struct para o vencedor
#define MAX_MATCHES 100
typedef struct {
	char nomeVencedor[50];
	int numeroVencedor;
	int resultadoVencedor;
	int totalPlayers;
} MatchHistory;

// Auto-incremented enum values
enum menuOption {
	SAIR,
	INICIAR,
	REINICIAR,
	HISTORICO
};

// VARIAVÉIS GLOBAIS //
Player players[MAX_PLAYERS];
int totalPlayers = 0;
int matchCreated = 0;
int debugMode = 0;

MatchHistory matchHistory[MAX_MATCHES];
int matchCount = 0; // Quantidade de partidas jogadas e salvas no histórico

// VETOR DE OPERAÇÕES //
char operations[4] = {'+', '-', '*', '/'};

int main(int argc, char *argv[]) {
	
	if (argc > 1 && strcmp(argv[1], "--debug") == 0) {
		debugMode = 1;
		
		printf("[SYSTEM] Debug mode activated.\n");
		my_sleep(1000);
	}
	
	enum menuOption option;
	
	int gameSys = 1; // Sistema do math operations game
	
	srand(time(NULL));
	
	do {
		clearScreen();
		printf("====================================================\n");
		printf("           JOGO DE OPERACOES MATEMATICAS        \n");
		printf("                    MATH GAME                     \n");
		printf("====================================================\n");
		printf("     Selecione uma opcao ou digite'0' para sair     \n");
		printf("----------------------------------------------------\n");
		
		printf("1. Iniciar jogo.\n");
		printf("2. Reiniciar partida anterior.\n");
		printf("3. Exibir historico / Vencedores.\n");
		printf("0. Confirmar e sair do programa.\n\n");
		
		option = (enum menuOption) errorEntry();
		
		switch(option) {
			case SAIR:{
				if (confirmAction("Voce tem certeza de que deseja sair do programa?"))
				{
					printf("\n-- Analizando as partidas feitas durante o jogo...\n");
					my_sleep(2000); // Substituiu Sleep(2000);
					
					showMatchHistory();
					
					printf("\n-- Saindo do programa... por favor espere...");
					my_sleep(3000); // 3 segundos (s000 ms)
					
					return EXIT_SUCCESS;
				}
				
				printf("-- Retornando ao menu principal.\n");
				my_sleep(1000); // 1 segundo (1000 ms)
				break;
			}
			
			case INICIAR: {
				if (matchCreated == 1) {
					printf("-- Uma partida ainda está ativa.\n");
					printf("-- Reinicie a partida recente antes de iniciar uma nova.\n");
					waitEnter();
					break;
				}
				
				createPlayers();
				
				if (totalPlayers > 0) {
					waitEnter();
					showPlayers();
					calculateResults();
					showWinner();
                    matchCreated = 1;
                    waitEnter();
				} else {
					waitEnter();
				}
				break;
			}
			case REINICIAR: {
				restartGame();
				my_sleep(1000);
				break;
			}
			case HISTORICO: {
				showMatchHistory();
				waitEnter();
				break;
			}
			default:
				printf("-- Opcao invalida!\n");
				my_sleep(1000);
		}
	} while (gameSys);
	
	return EXIT_SUCCESS;
}

// ---------------------------------------------
//            Players Management
//----------------------------------------------

// FUNÇÃO VOID PARA CRIAÇÃO DOS JOGADORES
void createPlayers() {
	int inputPlayers; // Variável temporária para validar antes da global
	
	debugLog("Entrando em createPlayers()");
		
	printf("Quantos jogadores voce deseja criar? (MAX 6): ");
	inputPlayers = errorEntry();
	
	debugLog("Quantidade informada: %d", inputPlayers);
	
	if (inputPlayers > MAX_PLAYERS) {
		debugLog("Quantidade excedeu MAX_PLAYERS (%d)", MAX_PLAYERS);
		printf("Limite maximo de jogadores atingido.\n");
		totalPlayers = 0;
		return;
	}
	
	if (inputPlayers <= 0) {
		debugLog("Nenhum jogador sera criado.");
		printf("-- Sem jogadores disponiveis.\n");
		totalPlayers = 0;
		return;
	}
	
	// Se passou nas validações, atualiza a variável global
	totalPlayers = inputPlayers;
	debugLog("totalPlayers definido como %d", totalPlayers);
	
	for (int i = 0; i < totalPlayers; i++) {
		printf("\nPlayer %d nome: ", i + 1);
		scanf(" %49[^\n]", players[i].nome);
		clearBuffer();
		
		// rand() gera números aleatórios de 1 a 100
		players[i].numero = rand() % 100 + 1;
		
		debugLog(
            "Jogador %d criado | Nome: %s | Numero: %d",
            i + 1,
            players[i].nome,
            players[i].numero
        );
				
		printf("Numero aleatorio gerado: %d\n", players[i].numero);
	}
}

// FUNÇÃO PARA MOSTRAR OS JOGADORES
void showPlayers() {
	printf("\n=== Jogadores Registrados: ===\n\n");
	
	for (int i = 0; i < totalPlayers; i++) {
		printf("%d - %s (Numero base: %d)\n",
		i + 1, players[i].nome, players[i].numero);
	}
	printf("=======================\n");
}

// FUNÇÃO PARA CALCULAR OS RESULTADOS
void calculateResults() {
	if (totalPlayers == 0) {
		printf("-- Sem jogadores disponiveis.\n");
		return;
	}
	
	printf("\n=== Calculando os resultados ===\n");
	for (int i = 0; i < totalPlayers; i++) {
		// Salvando diretamente na struct do jogador para não perder os dados
		players[i].operacao = operations[rand() % 4]; // Sorteia qual operação matemática será feita
		players[i].valorOperacao = rand() % 20 + 1; // Define por qual valor o número base do jogador será somado, multiplicado,
		                                            // Subtraído, dividido na rodada atual
		debugLog(
            "Jogador %d | Numero: %d | Operacao: %c | Valor: %d",
            i + 1,
            players[i].numero,
            players[i].operacao,
            players[i].valorOperacao
        );
                                            
		switch(players[i].operacao) {
			case '+':
				players[i].resultado =
				players[i].numero + players[i].valorOperacao;
				break;
				
			case '-':
				players[i].resultado =
				players[i].numero - players[i].valorOperacao;
			    break;
			    
			case '*':
				players[i].resultado =
				players[i].numero * players[i].valorOperacao;
			    break;
			    
			case '/':
				if (players[i].valorOperacao == 0) players[i].valorOperacao = 1;
				players[i].resultado = players[i].numero / players[i].valorOperacao;
			    break;			
		} 
		
		debugLog(
            "Jogador %d | Resultado calculado: %d",
            i + 1,
            players[i].resultado
        );
		
		printf("\nJogador: %s\n", players[i].nome); 
		printf("Numero base: %d\n", players[i].numero);
        printf("Operacao: %c %d\n",players[i].operacao, players[i].valorOperacao);
        printf("Resultado final: %d\n", players[i].resultado);
        printf("-----------------------\n");                                            
	}
}

// FUNÇÃO PARA MOSTRAR O VENCEDOR
void showWinner() {
	if (totalPlayers == 0) return;
	int vencedor = 0;
	
	debugLog("Iniciando busca pelo vencedor.");

    for (int i = 1; i < totalPlayers; i++) {
        debugLog(
            "Comparando jogador %d (%d) com jogador %d (%d)",
            i,
            players[i].resultado,
            vencedor,
            players[vencedor].resultado
        );

        if (players[i].resultado > players[vencedor].resultado) {
            vencedor = i;

            debugLog("Novo vencedor temporario: jogador %d", vencedor);
        }
    }
	
	for(int i = 1; i < totalPlayers;i++) {
        if(players[i].resultado > players[vencedor].resultado) {
            vencedor = i;
        }
    }
    
    printf("\n=======================\n");
    printf("       VENCEDOR!       \n");
    printf("=======================\n");
    printf("Nome:   %s\n", players[vencedor].nome);
    printf("Numero base:   %d\n", players[vencedor].numero);
    printf("Resultado: %d\n", players[vencedor].resultado);
    printf("=======================\n");
    
    // Salva o vencedor no histórico se ainda houver espaço no vetor
    if (matchCount < MAX_MATCHES) {
    	strcpy(matchHistory[matchCount].nomeVencedor, players[vencedor].nome);
        matchHistory[matchCount].numeroVencedor = players[vencedor].numero;
        matchHistory[matchCount].resultadoVencedor = players[vencedor].resultado;
        matchHistory[matchCount].totalPlayers = totalPlayers;
        matchCount++; // Incrementa o contador total de partidas jogadas
	}
}

// FUNÇÃO PARA MOSTRAR O HISTORICO
void showMatchHistory() {
	printf("\n=====================================\n");
	printf("        HISTORICO / VENCEDORES      \n");
	printf("=====================================\n");
	
	if (matchCount == 0) {
		printf("-- Nenhuma partida foi feita durante essa sessao.\n");
		printf("=====================================\n");
		return;
	}
	
	printf("\n-- Rodadas de jogo feitas: %d\n", matchCount);
	
	// 1. Encontra a maior pontuação (Highest Winner Score)
	int highestScore = matchHistory[0].resultadoVencedor;
	char highestWinner[50];
	strcpy(highestWinner, matchHistory[0].nomeVencedor);
	
	for (int i = 0; i < matchCount; i++) {
		printf("Rodada %d - Vencedor: %s | Numero base: %d | Score Final: %d\n",
		i + 1,
		matchHistory[i].nomeVencedor,
		matchHistory[i].numeroVencedor,
		matchHistory[i].resultadoVencedor);
		
		// Atualiza o maior score encontrado
		if (matchHistory[i].resultadoVencedor > highestScore) {
			highestScore = matchHistory[i].resultadoVencedor;
			strcpy(highestWinner, matchHistory[i].nomeVencedor);
		}
	}
	printf("=====================================\n");
	
	// 2. Exibe o Recordista / Maior Pontuação
	printf("SCORE MAIS ALTO: %d (Player: %s)\n", highestScore, highestWinner);
	
	// 3. Exibe os dados da última partida (índice matchCount - 1)
	int lastIndex = matchCount - 1;
	printf("VENCEDOR DA ULTIMA PARTIDA: %s\n", matchHistory[lastIndex].nomeVencedor);
	printf("JOGADORES NA ULTIMA PARTIDA: %d\n", matchHistory[lastIndex].totalPlayers);
	
	printf("=====================================\n");
}

// FUNÇÃO PARA REINICIAR O JOGO
void restartGame() {
	if (matchCreated == 0) {
		// Valida se existe uma partida para ser reiniciada
		printf("\n-- Nao ha partidas ativas para reiniciar.\n"); 
		return;
	}

	if (!confirmAction("Confirmar Restart?"))
	{
		printf("\n-- Restart cancelado.");
		printf("-- Retornando ao menu principal...\n");
		my_sleep(1500);
		return;
	}
    
    totalPlayers = 0; // Reseta os jogadores
    matchCreated = 0; // Reseta o estado da partida
    	
    printf("\n-- Partida anterior apagada com sucesso.\n");
}


// ---------------------------------------------
//            Funções auxiliares
//----------------------------------------------

// Limpar o buffer
void clearBuffer() {
	int c;
	while ((c = getchar()) != '\n' && c != EOF);
}

// Validação de entrada
void waitEnter() {
    printf("\n-- Pressione ENTER para continuar...");
    getchar();
}


// Validar erro de entrada
int errorEntry() {
	int value;
	
	while (scanf("%d", &value) != 1) {		
	   printf("-- [ERROR!] Numero invalido. Tente de novo: ");
	   clearBuffer();
	}
	
	clearBuffer();  // limpa o ENTER após uma entrada válida	
	return value;
}

// Limpamento de tela multiplataforma
void clearScreen() {
#if defined(_WIN32) || defined(_WIN64)
    system("cls");
#else
    system("clear");
#endif
}

// Debug do programa
void debugLog(const char format[], ...) {
    if (!debugMode)
        return;

    va_list args;

    va_start(args, format);

    printf("[DEBUG] ");
    vprintf(format, args);
    printf("\n");

    va_end(args);
}

// Validar confirmação de ação
int confirmAction(const char message[]) {
	char answer[10];
	
	while(1) 
	{
		// Exibe a mensagem personalizada passada por parâmetro
	    printf("\n-- %s (sim/nao): ", message);
	    scanf("%9s", answer);
	    clearBuffer();
	    
	    // É necessário fazer um laço para converter a string inteira para minúsculas
	    // Ou utilizar um ponteiro, aqui utilizo um laço for
	    for (int i = 0; answer[i] != '\0'; i++) {
        answer[i] = tolower((unsigned char)answer[i]);
        }
        
        // Retorna 1 se for "sim", 0 se for "nao"
        if (strcmp(answer, "sim") == 0) 
            return 1;
            
        if (strcmp(answer, "nao") == 0) 
            return 0;
            
        printf("-- Opcao invalida. Por favor digite 'sim' ou 'nao'.\n");
	}
}