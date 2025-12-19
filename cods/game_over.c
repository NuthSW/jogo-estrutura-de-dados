#include <ncurses.h>
#include <string.h>
#include <unistd.h>
#include "../includes/game_over.h"
#include "../includes/stats.h"
#include "../includes/player.h"

// Função para desenhar estatísticas compactas (ajustada para a tela de game over)
void desenhar_stats_compactas(Player *p, int start_x, int start_y, int player_num) {
    // Título
    attron(A_BOLD);
    if (player_num == 1) {
        attron(COLOR_PAIR(1)); // Vermelho
    } else {
        attron(COLOR_PAIR(2)); // Azul
    }
    
    mvprintw(start_y, start_x + (STATS_WIDTH/2) - 4, "PLAYER %d", player_num);
    attroff(A_BOLD);
    if (player_num == 1) {
        attroff(COLOR_PAIR(1));
    } else {
        attroff(COLOR_PAIR(2));
    }
    
    // Linha separadora
    attron(COLOR_PAIR(5));
    mvhline(start_y + 1, start_x, '-', STATS_WIDTH);
    attroff(COLOR_PAIR(5));

    int linha = start_y + 2;
    
    // Nome e emoji na mesma linha
    mvprintw(linha++, start_x, "%s %s", p->emoji, p->nome);
    
    // Linha separadora
    attron(COLOR_PAIR(5));
    mvhline(linha++, start_x, '-', STATS_WIDTH);
    attroff(COLOR_PAIR(5));
    
    // Vida
    attron(A_BOLD);
    mvprintw(linha++, start_x, "VIDA: %d/100", p->vida);
    attroff(A_BOLD);
    
    // Barra de vida compacta
    int vida_barra = (p->vida * (STATS_WIDTH-4)) / 100;
    mvprintw(linha, start_x, "[");
    for (int i = 0; i < STATS_WIDTH-4; i++) {
        if (i < vida_barra) {
            if (player_num == 1) attron(COLOR_PAIR(1));
            else attron(COLOR_PAIR(2));
            mvaddch(linha, start_x + 1 + i, '#');
            if (player_num == 1) attroff(COLOR_PAIR(1));
            else attroff(COLOR_PAIR(2));
        } else {
            mvaddch(linha, start_x + 1 + i, '.');
        }
    }
    mvprintw(linha, start_x + STATS_WIDTH - 3, "]");
    linha++;
    
    // Linha separadora
    attron(COLOR_PAIR(5));
    mvhline(linha++, start_x, '-', STATS_WIDTH);
    attroff(COLOR_PAIR(5));
    
    // Estatísticas de combate (2 colunas)
    attron(COLOR_PAIR(1));
    mvprintw(linha, start_x, "Kills: %d", p->kills);
    mvprintw(linha, start_x + STATS_WIDTH/2, "Mortes: %d", p->mortes);
    attroff(COLOR_PAIR(1));
    linha++;
    
    attron(COLOR_PAIR(2));
    mvprintw(linha, start_x, "Dano: %d", p->dano_causado);
    mvprintw(linha, start_x + STATS_WIDTH/2, "Sofreu: %d", p->dano_sofrido);
    attroff(COLOR_PAIR(2));
    linha++;
    
    // Linha separadora
    attron(COLOR_PAIR(5));
    mvhline(linha++, start_x, '-', STATS_WIDTH);
    attroff(COLOR_PAIR(5));
    
    // Estatísticas de jogo (2 colunas)
    attron(COLOR_PAIR(3));
    mvprintw(linha, start_x, "Bombas: %d", p->bombas_jogadas);
    mvprintw(linha, start_x + STATS_WIDTH/2, " Itens: %d", p->itens_pegos);
    attroff(COLOR_PAIR(3));
    linha++;
    
    attron(COLOR_PAIR(4));
    mvprintw(linha, start_x, "Distância: %d", p->distancia_percorrida);
    mvprintw(linha, start_x + STATS_WIDTH/2, " Obstáculos: %d", p->obstaculos_destruidos);
    attroff(COLOR_PAIR(4));
    linha++;
    
    // Vitórias e dano total
    attron(COLOR_PAIR(5) | A_BOLD);
    mvprintw(linha, start_x, "Vitórias: %d", p->cont_vitorias);
    mvprintw(linha, start_x + STATS_WIDTH/2, " Dano Total: %d", p->cont_dano);
    attroff(COLOR_PAIR(5) | A_BOLD);
}

// Função para desenhar o quadro de estatísticas final
void desenhar_stats_final(Player *p1, Player *p2, int start_x, int start_y) {
    // Quadro do jogador 1 (esquerda) - ajustado para caber na caixa
    int stats_x1 = start_x;
    int stats_x2 = start_x + STATS_WIDTH + 5; // Menos espaço entre os quadros
    
    desenhar_stats_compactas(p1, stats_x1, start_y, 1);
    desenhar_stats_compactas(p2, stats_x2, start_y, 2);
}

// Função para mostrar a tela de fim de jogo
void mostrar_tela_game_over(Player *p1, Player *p2) {
    // Limpar completamente a tela
    clear();
    refresh();
    
    // Aguardar um pouco para garantir que a tela está limpa
    sleep(1);
    
    // Limpar novamente para garantir
    clear();
    
    // Calcular dimensões centrais
    int screen_width, screen_height;
    getmaxyx(stdscr, screen_height, screen_width);
    
    // Aumentar ligeiramente as dimensões para caber tudo
    int game_over_width = 85;  // Aumentado de 80 para 85
    int game_over_height = 28; // Aumentado de 24 para 28
    
    int start_x = (screen_width - game_over_width) / 2;
    int start_y = (screen_height - game_over_height) / 2;
    
    // Desenhar borda da tela (igual ao estilo do login)
    attron(COLOR_PAIR(5) | A_BOLD);
    mvprintw(start_y, start_x + 5, "╔═══════════════════════════════════════════════════════════════╗");
    for (int y = start_y + 1; y < start_y + game_over_height - 1; y++) {
        mvaddch(y, start_x, '║');
        mvaddch(y, start_x + game_over_width - 1, '║');
    }
    mvprintw(start_y + game_over_height - 1, start_x + 5, "╚═══════════════════════════════════════════════════════════════╝");
    attroff(COLOR_PAIR(5) | A_BOLD);
    
    // Título
    attron(A_BOLD | COLOR_PAIR(5));
    mvprintw(start_y + 1, start_x + (game_over_width/2) - 10, "🎮 FIM DE JOGO 🎮");
    attroff(A_BOLD | COLOR_PAIR(5));
    
    // Linha separadora
    attron(COLOR_PAIR(3));
    mvprintw(start_y + 2, start_x + 9, "─────────────────────────────────────────────────────────");
    attroff(COLOR_PAIR(3));
    
    // Determinar vencedor e perdedor
    Player *vencedor = NULL;
    Player *perdedor = NULL;
    int empate = 0;
    
    if (p1->vida > 0 && p2->vida > 0) {
        empate = 1;
    } else if (p1->vida > 0) {
        vencedor = p1;
        perdedor = p2;
    } else if (p2->vida > 0) {
        vencedor = p2;
        perdedor = p1;
    } else {
        empate = 1;
    }
    
    int linha_atual = start_y + 4;
    
    // Mensagens de resultado
    if (empate) {
        attron(A_BOLD | COLOR_PAIR(3));
        mvprintw(linha_atual++, start_x + (game_over_width/2) - 7, "🤝 EMPATE! 🤝");
        attroff(A_BOLD | COLOR_PAIR(3));
    } else {
        // Mensagem de vitória (verde)
        attron(A_BOLD | COLOR_PAIR(4));
        char msg_vitoria[100];
        snprintf(msg_vitoria, sizeof(msg_vitoria), "🏆 VITORIA: %s %s 🏆", vencedor->nome, vencedor->emoji);
        mvprintw(linha_atual, start_x + (game_over_width/2) - strlen(msg_vitoria)/2, "%s", msg_vitoria);
        attroff(A_BOLD | COLOR_PAIR(4));
        linha_atual++;
        
        // Mensagem de derrota (vermelho)
        attron(A_BOLD | COLOR_PAIR(1));
        char msg_derrota[100];
        snprintf(msg_derrota, sizeof(msg_derrota), "💀 DERROTA: %s %s 💀", perdedor->nome, perdedor->emoji);
        mvprintw(linha_atual, start_x + (game_over_width/2) - strlen(msg_derrota)/2, "%s", msg_derrota);
        attroff(A_BOLD | COLOR_PAIR(1));
        linha_atual++;
    }
    
    linha_atual += 1; // Espaço menor
    
    // Linha separadora antes das estatísticas
    attron(COLOR_PAIR(5));
    mvprintw(linha_atual, start_x + 7, "════════════════════════════════════════════════════════════");
    attroff(COLOR_PAIR(5));
    linha_atual += 1;
    
    // Desenhar estatísticas (ajustadas para caber)
    desenhar_stats_final(p1, p2, start_x + 8, linha_atual);
    
    linha_atual += 13; // Altura das estatísticas compactas
    
    // Linha separadora após estatísticas
    attron(COLOR_PAIR(5));
    mvprintw(linha_atual, start_x + 7, "════════════════════════════════════════════════════════════");
    attroff(COLOR_PAIR(5));
    linha_atual += 1;
    
    // Mensagem de instrução
    attron(COLOR_PAIR(3) | A_BOLD);
    mvprintw(linha_atual, start_x + (game_over_width/2) - 26, "Pressione ENTER para voltar ao menu principal");
    attroff(COLOR_PAIR(3) | A_BOLD);
    
    linha_atual += 1;
    
    // Feedback visual de pressionar ENTER
    attron(COLOR_PAIR(4) | A_BLINK | A_BOLD);
    mvprintw(linha_atual, start_x + (game_over_width/2) - 13, "[ Pressione ENTER ]");
    attroff(COLOR_PAIR(4) | A_BLINK | A_BOLD);
    
    refresh();
}

// Função para processar input na tela de fim de jogo
int processar_input_game_over() {
    while (1) {
        int ch = getch();
        
        if (ch == '\n' || ch == KEY_ENTER) {  // ENTER
            return 0; // Retorna 0 para voltar ao menu
        }
        
        // Se ESC for pressionado, sair completamente
        if (ch == 27) {  // ESC
            return 1; // Retorna 1 para sair completamente
        }
    }
}
