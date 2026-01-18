/**
*
* Solution to course project # <№7>
* Introduction to programming course
* Faculty of Mathematics and Informatics of Sofia University
* Winter semester 2025/2026
*
* @author <Daniil Lopuhov>
* @idnumber <1MI8000090>
* @compiler <VC>
*
* <This is file with entire code>
*
*/

#include <iostream>
#include <fstream>

// Constants
const int MAX_NAME_SIZE = 30;
const int INITIAL_HAND_SIZE = 14;
const int TOTAL_TILES = 106;
const int MAX_PLAYERS = 4;
const int MIN_PLAYERS = 2;

// Structures
struct Tile {
    int value; // 1-13
    char color; // R, G, B, Y
};

struct Player {
    char name[MAX_NAME_SIZE];
    Tile* hand;
    int hand_size;
};

// Global-like constants for logic
const char COLORS[] = { 'R', 'G', 'B', 'Y' };

// Function Prototypes
void show_menu();
void play_game();
void show_scores();
void save_winner(const char* name);
void init_deck(Tile* deck);
void shuffle_deck(Tile* deck);
void print_hand(const Player& p);
void add_tile(Player& p, Tile t);

// Main Function
int main() {
    int choice = 0;

    while (choice != 3) {
        show_menu();
        std::cin >> choice;

        if (choice == 1) {
            play_game();
        }
        else if (choice == 2) {
            show_scores();
        }
    }

    return 0;
}

void show_menu() {
    std::cout << "--- RUMMIKUB MENU ---" << std::endl;
    std::cout << "1. New Game" << std::endl;
    std::cout << "2. High Scores" << std::endl;
    std::cout << "3. Exit" << std::endl;
    std::cout << "Choice: ";
}

void init_deck(Tile* deck) {
    int index = 0;
    for (int i = 0; i < 2; i++) {
        for (int c = 0; c < 4; c++) {
            for (int v = 1; v <= 13; v++) {
                deck[index].value = v;
                deck[index].color = COLORS[c];
                index++;
            }
        }
    }
    // Jokers (represented as value 0)
    deck[104].value = 0; deck[104].color = 'J';
    deck[105].value = 0; deck[105].color = 'J';
}

void shuffle_deck(Tile* deck) {
    // Simple pseudo-random swap
    for (int i = 0; i < TOTAL_TILES; i++) {
        int target = i + (13 % (TOTAL_TILES - i));
        Tile temp = deck[i];
        deck[i] = deck[target];
        deck[target] = temp;
    }
}

void add_tile(Player& p, Tile t) {
    Tile* new_hand = new Tile[p.hand_size + 1];
    for (int i = 0; i < p.hand_size; i++) {
        new_hand[i] = p.hand[i];
    }
    new_hand[p.hand_size] = t;
    delete[] p.hand;
    p.hand = new_hand;
    p.hand_size++;
}

void print_hand(const Player& p) {
    std::cout << p.name << "'s hand: ";
    for (int i = 0; i < p.hand_size; i++) {
        if (p.hand[i].value == 0) {
            std::cout << "[JKR] ";
        }
        else {
            std::cout << "[" << p.hand[i].value << p.hand[i].color << "] ";
        }
    }
    std::cout << std::endl;
}

void play_game() {
    int num_players;
    std::cout << "Enter number of players (2-4): ";
    std::cin >> num_players;

    if (num_players < MIN_PLAYERS || num_players > MAX_PLAYERS) {
        std::cout << "Invalid player count!" << std::endl;
        return;
    }

    Player* players = new Player[num_players];
    Tile* deck = new Tile[TOTAL_TILES];
    init_deck(deck);
    shuffle_deck(deck);

    int deck_ptr = 0;

    for (int i = 0; i < num_players; i++) {
        std::cout << "Enter name for Player " << i + 1 << ": ";
        std::cin >> players[i].name;
        players[i].hand = nullptr;
        players[i].hand_size = 0;

        for (int j = 0; j < INITIAL_HAND_SIZE; j++) {
            add_tile(players[i], deck[deck_ptr++]);
        }
    }

    bool game_over = false;
    int turn = 0;

    while (!game_over) {
        std::cout << "\n--- " << players[turn].name << "'s Turn ---" << std::endl;
        print_hand(players[turn]);

        std::cout << "1. Draw Tile\n2. End Turn (Simulated)\n3. Declare Win" << std::endl;
        int action;
        std::cin >> action;

        if (action == 1 && deck_ptr < TOTAL_TILES) {
            add_tile(players[turn], deck[deck_ptr++]);
        }
        else if (action == 3) {
            std::cout << players[turn].name << " wins!" << std::endl;
            save_winner(players[turn].name);
            game_over = true;
        }

        turn = (turn + 1) % num_players;
        if (deck_ptr >= TOTAL_TILES) {
            game_over = true;
        }
    }

    // Cleanup
    for (int i = 0; i < num_players; i++) {
        delete[] players[i].hand;
    }
    delete[] players;
    delete[] deck;
}

void save_winner(const char* name) {
    std::ofstream file("scores.txt", std::ios::app);
    if (file.is_open()) {
        file << name << " 100" << std::endl; // Default score 100 for win
        file.close();
    }
}

void show_scores() {
    std::ifstream file("scores.txt");
    if (!file.is_open()) {
        std::cout << "No scores available." << std::endl;
        return;
    }

    std::cout << "\n--- HIGH SCORES ---" << std::endl;
    char name[MAX_NAME_SIZE];
    int score;
    while (file >> name >> score) {
        std::cout << name << ": " << score << std::endl;
    }
    file.close();
    std::cout << "-------------------\n";
}