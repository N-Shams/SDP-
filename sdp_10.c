#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

// Structure definitions
struct Question {
    char question[256];
    char options[4][100];
    int correct_answer;
    char category[50];
};

struct Player {
    char name[50];
    int current_stage;
    int prize_won;
    int questions_answered;
    int helpline_used;
    int second_chance_used;
    char selected_category[50];
};

struct Stage {
    char name[30];
    int prize;
    int time_limit;
    int questions_count;
    int has_helpline;
};

struct Category {
    char name[50];
    int question_count;
    int start_index;
};

// Global variables
struct Question question_bank[120]; // 8 categories * 15 questions each
int total_questions = 0;
struct Stage stages[3] = {
    {"Explorer Stage", 10000, 20, 5, 0},
    {"Challenger Stage", 50000, 25, 5, 0},
    {"Warrior Stage", 100000, 30, 5, 1}
};

struct Category categories[8] = {
    {"Bangla & Bengali", 15, 0},
    {"Film & Music", 15, 15},
    {"Sports", 15, 30},
    {"History", 15, 45},
    {"Science", 15, 60},
    {"Food & Cooking", 15, 75},
    {"Politics", 15, 90},
    {"Fashion", 15, 105}
};

// Function prototypes
void initialize_game();
void load_questions();
void display_welcome();
void display_rules();
void display_categories();
int select_category();
int start_game();
int play_stage(struct Player *player, int stage_num, int category_index);
int ask_question(struct Question q, int time_limit, int helpline_available, struct Player *player);
void shuffle_category_questions(int category_index);
void use_helpline(struct Question *q);
void display_leaderboard();
void save_score(struct Player player);
void clear_screen();
void display_stage_info(int stage_num);
void display_progress(int current, int total);

// Main function
int main() {
    initialize_game();
    display_welcome();

    int choice;
    do {
        printf("\n*** MAIN MENU ***\n");
        printf("==================\n");
        printf("1. [>] Start Game\n");
        printf("2. [?] View Rules\n");
        printf("3. [*] Leaderboard\n");
        printf("4. [C] Categories\n");
        printf("5. [X] Exit\n");
        printf("Enter your choice (1-5): ");

        scanf("%d", &choice);

        switch(choice) {
            case 1:
                if (start_game()) {
                    printf("\n*** CONGRATULATIONS! YOU'RE THE QUIZILLIONAIRE! ***\n");
                } else {
                    printf("\n*** Game Over! Better luck next time! ***\n");
                }
                break;
            case 2:
                display_rules();
                break;
            case 3:
                display_leaderboard();
                break;
            case 4:
                display_categories();
                break;
            case 5:
                printf("\nThanks for playing Quizillionaire! Goodbye!\n");
                break;
            default:
                printf("\n[!] Invalid choice! Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}

// Initialize game components
void initialize_game() {
    srand(time(NULL));
    load_questions();
    clear_screen();
}

// Load questions from predefined bank (15 questions per category)
void load_questions() {
    int q_index = 0;

    // BANGLA & BENGALI QUESTIONS (15 questions)
    strcpy(question_bank[q_index].question, "Who wrote 'Gitanjali'?");
    strcpy(question_bank[q_index].options[0], "Rabindranath Tagore");
    strcpy(question_bank[q_index].options[1], "Kazi Nazrul Islam");
    strcpy(question_bank[q_index].options[2], "Bankim Chandra");
    strcpy(question_bank[q_index].options[3], "Sarat Chandra");
    question_bank[q_index].correct_answer = 0;
    strcpy(question_bank[q_index].category, "Bangla & Bengali");
    q_index++;

    strcpy(question_bank[q_index].question, "What is the national flower of Bangladesh?");
    strcpy(question_bank[q_index].options[0], "Rose");
    strcpy(question_bank[q_index].options[1], "Lily");
    strcpy(question_bank[q_index].options[2], "Water Lily");
    strcpy(question_bank[q_index].options[3], "Jasmine");
    question_bank[q_index].correct_answer = 2;
    strcpy(question_bank[q_index].category, "Bangla & Bengali");
    q_index++;

    strcpy(question_bank[q_index].question, "Which river is called the lifeline of Bangladesh?");
    strcpy(question_bank[q_index].options[0], "Ganges");
    strcpy(question_bank[q_index].options[1], "Padma");
    strcpy(question_bank[q_index].options[2], "Meghna");
    strcpy(question_bank[q_index].options[3], "Jamuna");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Bangla & Bengali");
    q_index++;

    strcpy(question_bank[q_index].question, "Who is known as the 'Rebel Poet' of Bengal?");
    strcpy(question_bank[q_index].options[0], "Rabindranath Tagore");
    strcpy(question_bank[q_index].options[1], "Kazi Nazrul Islam");
    strcpy(question_bank[q_index].options[2], "Jibananda Das");
    strcpy(question_bank[q_index].options[3], "Sukanta Bhattacharya");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Bangla & Bengali");
    q_index++;

    strcpy(question_bank[q_index].question, "What is the capital of West Bengal?");
    strcpy(question_bank[q_index].options[0], "Howrah");
    strcpy(question_bank[q_index].options[1], "Kolkata");
    strcpy(question_bank[q_index].options[2], "Siliguri");
    strcpy(question_bank[q_index].options[3], "Durgapur");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Bangla & Bengali");
    q_index++;

    strcpy(question_bank[q_index].question, "Which is the longest river in Bangladesh?");
    strcpy(question_bank[q_index].options[0], "Padma");
    strcpy(question_bank[q_index].options[1], "Meghna");
    strcpy(question_bank[q_index].options[2], "Jamuna");
    strcpy(question_bank[q_index].options[3], "Surma");
    question_bank[q_index].correct_answer = 2;
    strcpy(question_bank[q_index].category, "Bangla & Bengali");
    q_index++;

    strcpy(question_bank[q_index].question, "What is the currency of Bangladesh?");
    strcpy(question_bank[q_index].options[0], "Rupee");
    strcpy(question_bank[q_index].options[1], "Taka");
    strcpy(question_bank[q_index].options[2], "Peso");
    strcpy(question_bank[q_index].options[3], "Dinar");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Bangla & Bengali");
    q_index++;

    strcpy(question_bank[q_index].question, "Who wrote 'Anandamath'?");
    strcpy(question_bank[q_index].options[0], "Rabindranath Tagore");
    strcpy(question_bank[q_index].options[1], "Bankim Chandra Chattopadhyay");
    strcpy(question_bank[q_index].options[2], "Sarat Chandra Chattopadhyay");
    strcpy(question_bank[q_index].options[3], "Bibhutibhushan Bandyopadhyay");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Bangla & Bengali");
    q_index++;

    strcpy(question_bank[q_index].question, "Which festival is known as the 'Festival of Colors' in Bengal?");
    strcpy(question_bank[q_index].options[0], "Durga Puja");
    strcpy(question_bank[q_index].options[1], "Kali Puja");
    strcpy(question_bank[q_index].options[2], "Holi");
    strcpy(question_bank[q_index].options[3], "Poila Boishakh");
    question_bank[q_index].correct_answer = 2;
    strcpy(question_bank[q_index].category, "Bangla & Bengali");
    q_index++;

    strcpy(question_bank[q_index].question, "What is the traditional Bengali New Year called?");
    strcpy(question_bank[q_index].options[0], "Poila Boishakh");
    strcpy(question_bank[q_index].options[1], "Durga Puja");
    strcpy(question_bank[q_index].options[2], "Kali Puja");
    strcpy(question_bank[q_index].options[3], "Saraswati Puja");
    question_bank[q_index].correct_answer = 0;
    strcpy(question_bank[q_index].category, "Bangla & Bengali");
    q_index++;

    strcpy(question_bank[q_index].question, "Which city is called the 'City of Joy'?");
    strcpy(question_bank[q_index].options[0], "Dhaka");
    strcpy(question_bank[q_index].options[1], "Kolkata");
    strcpy(question_bank[q_index].options[2], "Chittagong");
    strcpy(question_bank[q_index].options[3], "Sylhet");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Bangla & Bengali");
    q_index++;

    strcpy(question_bank[q_index].question, "What is the famous sweet dish of Bengal?");
    strcpy(question_bank[q_index].options[0], "Gulab Jamun");
    strcpy(question_bank[q_index].options[1], "Rasgulla");
    strcpy(question_bank[q_index].options[2], "Jalebi");
    strcpy(question_bank[q_index].options[3], "Laddu");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Bangla & Bengali");
    q_index++;

    strcpy(question_bank[q_index].question, "Which Nobel Prize did Rabindranath Tagore win?");
    strcpy(question_bank[q_index].options[0], "Physics");
    strcpy(question_bank[q_index].options[1], "Literature");
    strcpy(question_bank[q_index].options[2], "Peace");
    strcpy(question_bank[q_index].options[3], "Chemistry");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Bangla & Bengali");
    q_index++;

    strcpy(question_bank[q_index].question, "What is the traditional boat race of Bengal called?");
    strcpy(question_bank[q_index].options[0], "Nouka Baich");
    strcpy(question_bank[q_index].options[1], "Kabaddi");
    strcpy(question_bank[q_index].options[2], "Kho Kho");
    strcpy(question_bank[q_index].options[3], "Lathi Khela");
    question_bank[q_index].correct_answer = 0;
    strcpy(question_bank[q_index].category, "Bangla & Bengali");
    q_index++;

    strcpy(question_bank[q_index].question, "Which language movement took place in 1952?");
    strcpy(question_bank[q_index].options[0], "Hindi Movement");
    strcpy(question_bank[q_index].options[1], "Bengali Language Movement");
    strcpy(question_bank[q_index].options[2], "Urdu Movement");
    strcpy(question_bank[q_index].options[3], "English Movement");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Bangla & Bengali");
    q_index++;

    // FILM & MUSIC QUESTIONS (15 questions)
    strcpy(question_bank[q_index].question, "Who directed the movie 'Titanic'?");
    strcpy(question_bank[q_index].options[0], "Steven Spielberg");
    strcpy(question_bank[q_index].options[1], "James Cameron");
    strcpy(question_bank[q_index].options[2], "Christopher Nolan");
    strcpy(question_bank[q_index].options[3], "Martin Scorsese");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Film & Music");
    q_index++;

    strcpy(question_bank[q_index].question, "Which instrument has 88 keys?");
    strcpy(question_bank[q_index].options[0], "Guitar");
    strcpy(question_bank[q_index].options[1], "Violin");
    strcpy(question_bank[q_index].options[2], "Piano");
    strcpy(question_bank[q_index].options[3], "Flute");
    question_bank[q_index].correct_answer = 2;
    strcpy(question_bank[q_index].category, "Film & Music");
    q_index++;

    strcpy(question_bank[q_index].question, "Which movie won the first Academy Award for Best Picture?");
    strcpy(question_bank[q_index].options[0], "Wings");
    strcpy(question_bank[q_index].options[1], "Sunrise");
    strcpy(question_bank[q_index].options[2], "The Jazz Singer");
    strcpy(question_bank[q_index].options[3], "7th Heaven");
    question_bank[q_index].correct_answer = 0;
    strcpy(question_bank[q_index].category, "Film & Music");
    q_index++;

    strcpy(question_bank[q_index].question, "Who composed 'The Four Seasons'?");
    strcpy(question_bank[q_index].options[0], "Bach");
    strcpy(question_bank[q_index].options[1], "Mozart");
    strcpy(question_bank[q_index].options[2], "Vivaldi");
    strcpy(question_bank[q_index].options[3], "Beethoven");
    question_bank[q_index].correct_answer = 2;
    strcpy(question_bank[q_index].category, "Film & Music");
    q_index++;

    strcpy(question_bank[q_index].question, "Which film features the song 'My Heart Will Go On'?");
    strcpy(question_bank[q_index].options[0], "Ghost");
    strcpy(question_bank[q_index].options[1], "Titanic");
    strcpy(question_bank[q_index].options[2], "The Bodyguard");
    strcpy(question_bank[q_index].options[3], "Dirty Dancing");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Film & Music");
    q_index++;

    strcpy(question_bank[q_index].question, "Who is known as the 'King of Pop'?");
    strcpy(question_bank[q_index].options[0], "Elvis Presley");
    strcpy(question_bank[q_index].options[1], "Michael Jackson");
    strcpy(question_bank[q_index].options[2], "Prince");
    strcpy(question_bank[q_index].options[3], "Madonna");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Film & Music");
    q_index++;

    strcpy(question_bank[q_index].question, "Which movie features the character 'Jack Sparrow'?");
    strcpy(question_bank[q_index].options[0], "Titanic");
    strcpy(question_bank[q_index].options[1], "Pirates of the Caribbean");
    strcpy(question_bank[q_index].options[2], "The Mask");
    strcpy(question_bank[q_index].options[3], "Edward Scissorhands");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Film & Music");
    q_index++;

    strcpy(question_bank[q_index].question, "How many strings does a standard guitar have?");
    strcpy(question_bank[q_index].options[0], "4");
    strcpy(question_bank[q_index].options[1], "5");
    strcpy(question_bank[q_index].options[2], "6");
    strcpy(question_bank[q_index].options[3], "7");
    question_bank[q_index].correct_answer = 2;
    strcpy(question_bank[q_index].category, "Film & Music");
    q_index++;

    strcpy(question_bank[q_index].question, "Which band released the album 'Abbey Road'?");
    strcpy(question_bank[q_index].options[0], "The Rolling Stones");
    strcpy(question_bank[q_index].options[1], "The Beatles");
    strcpy(question_bank[q_index].options[2], "Led Zeppelin");
    strcpy(question_bank[q_index].options[3], "Pink Floyd");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Film & Music");
    q_index++;

    strcpy(question_bank[q_index].question, "Who directed the movie 'Jaws'?");
    strcpy(question_bank[q_index].options[0], "George Lucas");
    strcpy(question_bank[q_index].options[1], "Steven Spielberg");
    strcpy(question_bank[q_index].options[2], "Francis Ford Coppola");
    strcpy(question_bank[q_index].options[3], "Martin Scorsese");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Film & Music");
    q_index++;

    strcpy(question_bank[q_index].question, "Which Disney movie features the song 'Let It Go'?");
    strcpy(question_bank[q_index].options[0], "Moana");
    strcpy(question_bank[q_index].options[1], "Frozen");
    strcpy(question_bank[q_index].options[2], "Tangled");
    strcpy(question_bank[q_index].options[3], "The Little Mermaid");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Film & Music");
    q_index++;

    strcpy(question_bank[q_index].question, "What genre of music did Bob Marley popularize?");
    strcpy(question_bank[q_index].options[0], "Jazz");
    strcpy(question_bank[q_index].options[1], "Reggae");
    strcpy(question_bank[q_index].options[2], "Blues");
    strcpy(question_bank[q_index].options[3], "Rock");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Film & Music");
    q_index++;

    strcpy(question_bank[q_index].question, "Which movie won the Academy Award for Best Picture in 2020?");
    strcpy(question_bank[q_index].options[0], "1917");
    strcpy(question_bank[q_index].options[1], "Parasite");
    strcpy(question_bank[q_index].options[2], "Joker");
    strcpy(question_bank[q_index].options[3], "Once Upon a Time in Hollywood");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Film & Music");
    q_index++;

    strcpy(question_bank[q_index].question, "Who composed the music for 'Star Wars'?");
    strcpy(question_bank[q_index].options[0], "Hans Zimmer");
    strcpy(question_bank[q_index].options[1], "John Williams");
    strcpy(question_bank[q_index].options[2], "Danny Elfman");
    strcpy(question_bank[q_index].options[3], "Alan Silvestri");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Film & Music");
    q_index++;

    strcpy(question_bank[q_index].question, "Which singer is known as 'Queen B'?");
    strcpy(question_bank[q_index].options[0], "Rihanna");
    strcpy(question_bank[q_index].options[1], "Beyoncé");
    strcpy(question_bank[q_index].options[2], "Lady Gaga");
    strcpy(question_bank[q_index].options[3], "Ariana Grande");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Film & Music");
    q_index++;

    // SPORTS QUESTIONS (15 questions)
    strcpy(question_bank[q_index].question, "How many players are there in a cricket team?");
    strcpy(question_bank[q_index].options[0], "10");
    strcpy(question_bank[q_index].options[1], "11");
    strcpy(question_bank[q_index].options[2], "12");
    strcpy(question_bank[q_index].options[3], "9");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Sports");
    q_index++;

    strcpy(question_bank[q_index].question, "In which sport is the term 'slam dunk' used?");
    strcpy(question_bank[q_index].options[0], "Tennis");
    strcpy(question_bank[q_index].options[1], "Basketball");
    strcpy(question_bank[q_index].options[2], "Volleyball");
    strcpy(question_bank[q_index].options[3], "Football");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Sports");
    q_index++;

    strcpy(question_bank[q_index].question, "How many rings are there in the Olympic symbol?");
    strcpy(question_bank[q_index].options[0], "4");
    strcpy(question_bank[q_index].options[1], "5");
    strcpy(question_bank[q_index].options[2], "6");
    strcpy(question_bank[q_index].options[3], "7");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Sports");
    q_index++;

    strcpy(question_bank[q_index].question, "Which country hosted the 2016 Summer Olympics?");
    strcpy(question_bank[q_index].options[0], "China");
    strcpy(question_bank[q_index].options[1], "Brazil");
    strcpy(question_bank[q_index].options[2], "UK");
    strcpy(question_bank[q_index].options[3], "Japan");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Sports");
    q_index++;

    strcpy(question_bank[q_index].question, "What is the maximum score possible in ten-pin bowling?");
    strcpy(question_bank[q_index].options[0], "200");
    strcpy(question_bank[q_index].options[1], "250");
    strcpy(question_bank[q_index].options[2], "300");
    strcpy(question_bank[q_index].options[3], "350");
    question_bank[q_index].correct_answer = 2;
    strcpy(question_bank[q_index].category, "Sports");
    q_index++;

    strcpy(question_bank[q_index].question, "Which sport is known as 'The Beautiful Game'?");
    strcpy(question_bank[q_index].options[0], "Basketball");
    strcpy(question_bank[q_index].options[1], "Football/Soccer");
    strcpy(question_bank[q_index].options[2], "Tennis");
    strcpy(question_bank[q_index].options[3], "Cricket");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Sports");
    q_index++;

    strcpy(question_bank[q_index].question, "How many Grand Slam tournaments are there in tennis?");
    strcpy(question_bank[q_index].options[0], "3");
    strcpy(question_bank[q_index].options[1], "4");
    strcpy(question_bank[q_index].options[2], "5");
    strcpy(question_bank[q_index].options[3], "6");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Sports");
    q_index++;

    strcpy(question_bank[q_index].question, "Which country has won the most FIFA World Cups?");
    strcpy(question_bank[q_index].options[0], "Germany");
    strcpy(question_bank[q_index].options[1], "Brazil");
    strcpy(question_bank[q_index].options[2], "Argentina");
    strcpy(question_bank[q_index].options[3], "Italy");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Sports");
    q_index++;

    strcpy(question_bank[q_index].question, "In golf, what is a score of one under par called?");
    strcpy(question_bank[q_index].options[0], "Eagle");
    strcpy(question_bank[q_index].options[1], "Birdie");
    strcpy(question_bank[q_index].options[2], "Bogey");
    strcpy(question_bank[q_index].options[3], "Albatross");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Sports");
    q_index++;

    strcpy(question_bank[q_index].question, "Which sport uses a shuttlecock?");
    strcpy(question_bank[q_index].options[0], "Tennis");
    strcpy(question_bank[q_index].options[1], "Badminton");
    strcpy(question_bank[q_index].options[2], "Squash");
    strcpy(question_bank[q_index].options[3], "Table Tennis");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Sports");
    q_index++;

    strcpy(question_bank[q_index].question, "How long is a marathon race?");
    strcpy(question_bank[q_index].options[0], "26.2 miles");
    strcpy(question_bank[q_index].options[1], "26.2 kilometers");
    strcpy(question_bank[q_index].options[2], "25 miles");
    strcpy(question_bank[q_index].options[3], "30 kilometers");
    question_bank[q_index].correct_answer = 0;
    strcpy(question_bank[q_index].category, "Sports");
    q_index++;

    strcpy(question_bank[q_index].question, "Which boxer was known as 'The Greatest'?");
    strcpy(question_bank[q_index].options[0], "Mike Tyson");
    strcpy(question_bank[q_index].options[1], "Muhammad Ali");
    strcpy(question_bank[q_index].options[2], "Floyd Mayweather");
    strcpy(question_bank[q_index].options[3], "Sugar Ray Robinson");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Sports");
    q_index++;

    strcpy(question_bank[q_index].question, "In which sport would you perform a slam dunk?");
    strcpy(question_bank[q_index].options[0], "Volleyball");
    strcpy(question_bank[q_index].options[1], "Basketball");
    strcpy(question_bank[q_index].options[2], "Tennis");
    strcpy(question_bank[q_index].options[3], "Badminton");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Sports");
    q_index++;

    strcpy(question_bank[q_index].question, "Which team sport has 6 players on each side?");
    strcpy(question_bank[q_index].options[0], "Basketball");
    strcpy(question_bank[q_index].options[1], "Volleyball");
    strcpy(question_bank[q_index].options[2], "Hockey");
    strcpy(question_bank[q_index].options[3], "Water Polo");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Sports");
    q_index++;

    strcpy(question_bank[q_index].question, "What is the highest possible break in snooker?");
    strcpy(question_bank[q_index].options[0], "147");
    strcpy(question_bank[q_index].options[1], "150");
    strcpy(question_bank[q_index].options[2], "155");
    strcpy(question_bank[q_index].options[3], "160");
    question_bank[q_index].correct_answer = 0;
    strcpy(question_bank[q_index].category, "Sports");
    q_index++;

    // HISTORY QUESTIONS (15 questions)
    strcpy(question_bank[q_index].question, "When did World War II end?");
    strcpy(question_bank[q_index].options[0], "1944");
    strcpy(question_bank[q_index].options[1], "1945");
    strcpy(question_bank[q_index].options[2], "1946");
    strcpy(question_bank[q_index].options[3], "1947");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "History");
    q_index++;

    strcpy(question_bank[q_index].question, "Who was the first person to walk on the moon?");
    strcpy(question_bank[q_index].options[0], "Buzz Aldrin");
    strcpy(question_bank[q_index].options[1], "Neil Armstrong");
    strcpy(question_bank[q_index].options[2], "John Glenn");
    strcpy(question_bank[q_index].options[3], "Alan Shepard");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "History");
    q_index++;

    strcpy(question_bank[q_index].question, "In which year did the Berlin Wall fall?");
    strcpy(question_bank[q_index].options[0], "1987");
    strcpy(question_bank[q_index].options[1], "1988");
    strcpy(question_bank[q_index].options[2], "1989");
    strcpy(question_bank[q_index].options[3], "1990");
    question_bank[q_index].correct_answer = 2;
    strcpy(question_bank[q_index].category, "History");
    q_index++;

    strcpy(question_bank[q_index].question, "Who was the first President of the United States?");
    strcpy(question_bank[q_index].options[0], "Thomas Jefferson");
    strcpy(question_bank[q_index].options[1], "George Washington");
    strcpy(question_bank[q_index].options[2], "John Adams");
    strcpy(question_bank[q_index].options[3], "Benjamin Franklin");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "History");
    q_index++;

    strcpy(question_bank[q_index].question, "Which ancient wonder of the world was located in Alexandria?");
    strcpy(question_bank[q_index].options[0], "Hanging Gardens");
    strcpy(question_bank[q_index].options[1], "Lighthouse");
    strcpy(question_bank[q_index].options[2], "Colossus");
    strcpy(question_bank[q_index].options[3], "Mausoleum");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "History");
    q_index++;

    strcpy(question_bank[q_index].question, "Which empire was ruled by Julius Caesar?");
    strcpy(question_bank[q_index].options[0], "Greek Empire");
    strcpy(question_bank[q_index].options[1], "Roman Empire");
    strcpy(question_bank[q_index].options[2], "Persian Empire");
    strcpy(question_bank[q_index].options[3], "Egyptian Empire");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "History");
    q_index++;

    strcpy(question_bank[q_index].question, "In which year did the Titanic sink?");
    strcpy(question_bank[q_index].options[0], "1910");
    strcpy(question_bank[q_index].options[1], "1912");
    strcpy(question_bank[q_index].options[2], "1914");
    strcpy(question_bank[q_index].options[3], "1916");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "History");
    q_index++;

    strcpy(question_bank[q_index].question, "Who painted the ceiling of the Sistine Chapel?");
    strcpy(question_bank[q_index].options[0], "Leonardo da Vinci");
    strcpy(question_bank[q_index].options[1], "Michelangelo");
    strcpy(question_bank[q_index].options[2], "Raphael");
    strcpy(question_bank[q_index].options[3], "Donatello");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "History");
    q_index++;

    strcpy(question_bank[q_index].question, "Which war was fought between 1861-1865 in America?");
    strcpy(question_bank[q_index].options[0], "Revolutionary War");
    strcpy(question_bank[q_index].options[1], "Civil War");
    strcpy(question_bank[q_index].options[2], "War of 1812");
    strcpy(question_bank[q_index].options[3], "Spanish-American War");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "History");
    q_index++;

    strcpy(question_bank[q_index].question, "Who was the first woman to win a Nobel Prize?");
    strcpy(question_bank[q_index].options[0], "Marie Curie");
    strcpy(question_bank[q_index].options[1], "Mother Teresa");
    strcpy(question_bank[q_index].options[2], "Jane Addams");
    strcpy(question_bank[q_index].options[3], "Bertha von Suttner");
    question_bank[q_index].correct_answer = 0;
    strcpy(question_bank[q_index].category, "History");
    q_index++;

    strcpy(question_bank[q_index].question, "Which country gifted the Statue of Liberty to the USA?");
    strcpy(question_bank[q_index].options[0], "England");
    strcpy(question_bank[q_index].options[1], "France");
    strcpy(question_bank[q_index].options[2], "Spain");
    strcpy(question_bank[q_index].options[3], "Italy");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "History");
    q_index++;

    strcpy(question_bank[q_index].question, "What year did World War I begin?");
    strcpy(question_bank[q_index].options[0], "1912");
    strcpy(question_bank[q_index].options[1], "1914");
    strcpy(question_bank[q_index].options[2], "1916");
    strcpy(question_bank[q_index].options[3], "1918");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "History");
    q_index++;

    strcpy(question_bank[q_index].question, "Who was known as the 'Iron Chancellor'?");
    strcpy(question_bank[q_index].options[0], "Winston Churchill");
    strcpy(question_bank[q_index].options[1], "Otto von Bismarck");
    strcpy(question_bank[q_index].options[2], "Napoleon Bonaparte");
    strcpy(question_bank[q_index].options[3], "Adolf Hitler");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "History");
    q_index++;

    strcpy(question_bank[q_index].question, "Which ancient civilization built Machu Picchu?");
    strcpy(question_bank[q_index].options[0], "Aztecs");
    strcpy(question_bank[q_index].options[1], "Incas");
    strcpy(question_bank[q_index].options[2], "Mayans");
    strcpy(question_bank[q_index].options[3], "Olmecs");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "History");
    q_index++;

    strcpy(question_bank[q_index].question, "In which year did India gain independence?");
    strcpy(question_bank[q_index].options[0], "1945");
    strcpy(question_bank[q_index].options[1], "1947");
    strcpy(question_bank[q_index].options[2], "1948");
    strcpy(question_bank[q_index].options[3], "1950");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "History");
    q_index++;

    // SCIENCE QUESTIONS (15 questions)
    strcpy(question_bank[q_index].question, "What is the chemical symbol for gold?");
    strcpy(question_bank[q_index].options[0], "Go");
    strcpy(question_bank[q_index].options[1], "Gd");
    strcpy(question_bank[q_index].options[2], "Au");
    strcpy(question_bank[q_index].options[3], "Ag");
    question_bank[q_index].correct_answer = 2;
    strcpy(question_bank[q_index].category, "Science");
    q_index++;

    strcpy(question_bank[q_index].question, "How many bones are there in an adult human body?");
    strcpy(question_bank[q_index].options[0], "206");
    strcpy(question_bank[q_index].options[1], "208");
    strcpy(question_bank[q_index].options[2], "210");
    strcpy(question_bank[q_index].options[3], "204");
    question_bank[q_index].correct_answer = 0;
    strcpy(question_bank[q_index].category, "Science");
    q_index++;

    strcpy(question_bank[q_index].question, "What is the speed of light in vacuum?");
    strcpy(question_bank[q_index].options[0], "299,792,458 m/s");
    strcpy(question_bank[q_index].options[1], "300,000,000 m/s");
    strcpy(question_bank[q_index].options[2], "299,000,000 m/s");
    strcpy(question_bank[q_index].options[3], "298,792,458 m/s");
    question_bank[q_index].correct_answer = 0;
    strcpy(question_bank[q_index].category, "Science");
    q_index++;

    strcpy(question_bank[q_index].question, "Which planet is known as the Red Planet?");
    strcpy(question_bank[q_index].options[0], "Venus");
    strcpy(question_bank[q_index].options[1], "Mars");
    strcpy(question_bank[q_index].options[2], "Jupiter");
    strcpy(question_bank[q_index].options[3], "Saturn");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Science");
    q_index++;

    strcpy(question_bank[q_index].question, "What is the hardest natural substance on Earth?");
    strcpy(question_bank[q_index].options[0], "Gold");
    strcpy(question_bank[q_index].options[1], "Iron");
    strcpy(question_bank[q_index].options[2], "Diamond");
    strcpy(question_bank[q_index].options[3], "Platinum");
    question_bank[q_index].correct_answer = 2;
    strcpy(question_bank[q_index].category, "Science");
    q_index++;

    strcpy(question_bank[q_index].question, "What gas do plants absorb from the atmosphere?");
    strcpy(question_bank[q_index].options[0], "Oxygen");
    strcpy(question_bank[q_index].options[1], "Carbon Dioxide");
    strcpy(question_bank[q_index].options[2], "Nitrogen");
    strcpy(question_bank[q_index].options[3], "Hydrogen");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Science");
    q_index++;

    strcpy(question_bank[q_index].question, "What is the largest organ in the human body?");
    strcpy(question_bank[q_index].options[0], "Heart");
    strcpy(question_bank[q_index].options[1], "Skin");
    strcpy(question_bank[q_index].options[2], "Liver");
    strcpy(question_bank[q_index].options[3], "Brain");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Science");
    q_index++;

    strcpy(question_bank[q_index].question, "What is the chemical formula for water?");
    strcpy(question_bank[q_index].options[0], "H2O");
    strcpy(question_bank[q_index].options[1], "CO2");
    strcpy(question_bank[q_index].options[2], "NaCl");
    strcpy(question_bank[q_index].options[3], "O2");
    question_bank[q_index].correct_answer = 0;
    strcpy(question_bank[q_index].category, "Science");
    q_index++;

    strcpy(question_bank[q_index].question, "How many chambers does a human heart have?");
    strcpy(question_bank[q_index].options[0], "2");
    strcpy(question_bank[q_index].options[1], "4");
    strcpy(question_bank[q_index].options[2], "6");
    strcpy(question_bank[q_index].options[3], "8");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Science");
    q_index++;

    strcpy(question_bank[q_index].question, "What is the smallest unit of matter?");
    strcpy(question_bank[q_index].options[0], "Molecule");
    strcpy(question_bank[q_index].options[1], "Atom");
    strcpy(question_bank[q_index].options[2], "Cell");
    strcpy(question_bank[q_index].options[3], "Electron");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Science");
    q_index++;

    strcpy(question_bank[q_index].question, "Which scientist developed the theory of relativity?");
    strcpy(question_bank[q_index].options[0], "Isaac Newton");
    strcpy(question_bank[q_index].options[1], "Albert Einstein");
    strcpy(question_bank[q_index].options[2], "Galileo Galilei");
    strcpy(question_bank[q_index].options[3], "Stephen Hawking");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Science");
    q_index++;

    strcpy(question_bank[q_index].question, "What is the powerhouse of the cell?");
    strcpy(question_bank[q_index].options[0], "Nucleus");
    strcpy(question_bank[q_index].options[1], "Mitochondria");
    strcpy(question_bank[q_index].options[2], "Ribosome");
    strcpy(question_bank[q_index].options[3], "Cytoplasm");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Science");
    q_index++;

    strcpy(question_bank[q_index].question, "What type of animal is a dolphin?");
    strcpy(question_bank[q_index].options[0], "Fish");
    strcpy(question_bank[q_index].options[1], "Mammal");
    strcpy(question_bank[q_index].options[2], "Reptile");
    strcpy(question_bank[q_index].options[3], "Amphibian");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Science");
    q_index++;

    strcpy(question_bank[q_index].question, "What is the study of earthquakes called?");
    strcpy(question_bank[q_index].options[0], "Geology");
    strcpy(question_bank[q_index].options[1], "Seismology");
    strcpy(question_bank[q_index].options[2], "Meteorology");
    strcpy(question_bank[q_index].options[3], "Astronomy");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Science");
    q_index++;

    strcpy(question_bank[q_index].question, "Which blood type is known as the universal donor?");
    strcpy(question_bank[q_index].options[0], "A");
    strcpy(question_bank[q_index].options[1], "O");
    strcpy(question_bank[q_index].options[2], "B");
    strcpy(question_bank[q_index].options[3], "AB");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Science");
    q_index++;

    // FOOD & COOKING QUESTIONS (15 questions)
    strcpy(question_bank[q_index].question, "Which spice is derived from the Crocus flower?");
    strcpy(question_bank[q_index].options[0], "Turmeric");
    strcpy(question_bank[q_index].options[1], "Saffron");
    strcpy(question_bank[q_index].options[2], "Cardamom");
    strcpy(question_bank[q_index].options[3], "Cinnamon");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Food & Cooking");
    q_index++;

    strcpy(question_bank[q_index].question, "What is the main ingredient in guacamole?");
    strcpy(question_bank[q_index].options[0], "Tomato");
    strcpy(question_bank[q_index].options[1], "Onion");
    strcpy(question_bank[q_index].options[2], "Avocado");
    strcpy(question_bank[q_index].options[3], "Pepper");
    question_bank[q_index].correct_answer = 2;
    strcpy(question_bank[q_index].category, "Food & Cooking");
    q_index++;

    strcpy(question_bank[q_index].question, "Which country is famous for inventing pizza?");
    strcpy(question_bank[q_index].options[0], "France");
    strcpy(question_bank[q_index].options[1], "Italy");
    strcpy(question_bank[q_index].options[2], "Spain");
    strcpy(question_bank[q_index].options[3], "Greece");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Food & Cooking");
    q_index++;

    strcpy(question_bank[q_index].question, "What type of pastry is used to make profiteroles?");
    strcpy(question_bank[q_index].options[0], "Puff pastry");
    strcpy(question_bank[q_index].options[1], "Choux pastry");
    strcpy(question_bank[q_index].options[2], "Filo pastry");
    strcpy(question_bank[q_index].options[3], "Shortcrust pastry");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Food & Cooking");
    q_index++;

    strcpy(question_bank[q_index].question, "Which vitamin is produced when skin is exposed to sunlight?");
    strcpy(question_bank[q_index].options[0], "Vitamin A");
    strcpy(question_bank[q_index].options[1], "Vitamin B");
    strcpy(question_bank[q_index].options[2], "Vitamin C");
    strcpy(question_bank[q_index].options[3], "Vitamin D");
    question_bank[q_index].correct_answer = 3;
    strcpy(question_bank[q_index].category, "Food & Cooking");
    q_index++;

    strcpy(question_bank[q_index].question, "What is the most expensive spice in the world by weight?");
    strcpy(question_bank[q_index].options[0], "Vanilla");
    strcpy(question_bank[q_index].options[1], "Saffron");
    strcpy(question_bank[q_index].options[2], "Cardamom");
    strcpy(question_bank[q_index].options[3], "Black Pepper");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Food & Cooking");
    q_index++;

    strcpy(question_bank[q_index].question, "Which cooking method uses dry heat in an oven?");
    strcpy(question_bank[q_index].options[0], "Boiling");
    strcpy(question_bank[q_index].options[1], "Baking");
    strcpy(question_bank[q_index].options[2], "Steaming");
    strcpy(question_bank[q_index].options[3], "Poaching");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Food & Cooking");
    q_index++;

    strcpy(question_bank[q_index].question, "What is the main ingredient in hummus?");
    strcpy(question_bank[q_index].options[0], "Lentils");
    strcpy(question_bank[q_index].options[1], "Chickpeas");
    strcpy(question_bank[q_index].options[2], "Black beans");
    strcpy(question_bank[q_index].options[3], "Kidney beans");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Food & Cooking");
    q_index++;

    strcpy(question_bank[q_index].question, "Which fruit is known as the 'King of Fruits'?");
    strcpy(question_bank[q_index].options[0], "Apple");
    strcpy(question_bank[q_index].options[1], "Durian");
    strcpy(question_bank[q_index].options[2], "Mango");
    strcpy(question_bank[q_index].options[3], "Pineapple");
    question_bank[q_index].correct_answer = 2;
    strcpy(question_bank[q_index].category, "Food & Cooking");
    q_index++;

    strcpy(question_bank[q_index].question, "What temperature should chicken be cooked to for food safety?");
    strcpy(question_bank[q_index].options[0], "145°F");
    strcpy(question_bank[q_index].options[1], "165°F");
    strcpy(question_bank[q_index].options[2], "180°F");
    strcpy(question_bank[q_index].options[3], "200°F");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Food & Cooking");
    q_index++;

    strcpy(question_bank[q_index].question, "Which herb is traditionally used in pesto sauce?");
    strcpy(question_bank[q_index].options[0], "Oregano");
    strcpy(question_bank[q_index].options[1], "Basil");
    strcpy(question_bank[q_index].options[2], "Thyme");
    strcpy(question_bank[q_index].options[3], "Rosemary");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Food & Cooking");
    q_index++;

    strcpy(question_bank[q_index].question, "What type of cheese is traditionally used on pizza?");
    strcpy(question_bank[q_index].options[0], "Cheddar");
    strcpy(question_bank[q_index].options[1], "Mozzarella");
    strcpy(question_bank[q_index].options[2], "Swiss");
    strcpy(question_bank[q_index].options[3], "Parmesan");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Food & Cooking");
    q_index++;

    strcpy(question_bank[q_index].question, "Which cooking technique involves cooking food in its own fat?");
    strcpy(question_bank[q_index].options[0], "Braising");
    strcpy(question_bank[q_index].options[1], "Confit");
    strcpy(question_bank[q_index].options[2], "Grilling");
    strcpy(question_bank[q_index].options[3], "Roasting");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Food & Cooking");
    q_index++;

    strcpy(question_bank[q_index].question, "What is the main ingredient in traditional Japanese miso soup?");
    strcpy(question_bank[q_index].options[0], "Soy sauce");
    strcpy(question_bank[q_index].options[1], "Miso paste");
    strcpy(question_bank[q_index].options[2], "Rice vinegar");
    strcpy(question_bank[q_index].options[3], "Sesame oil");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Food & Cooking");
    q_index++;

    strcpy(question_bank[q_index].question, "Which nut is used to make marzipan?");
    strcpy(question_bank[q_index].options[0], "Walnut");
    strcpy(question_bank[q_index].options[1], "Almond");
    strcpy(question_bank[q_index].options[2], "Hazelnut");
    strcpy(question_bank[q_index].options[3], "Pecan");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Food & Cooking");
    q_index++;

    // POLITICS QUESTIONS (15 questions)
    strcpy(question_bank[q_index].question, "How many members are there in the US Senate?");
    strcpy(question_bank[q_index].options[0], "50");
    strcpy(question_bank[q_index].options[1], "100");
    strcpy(question_bank[q_index].options[2], "435");
    strcpy(question_bank[q_index].options[3], "538");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Politics");
    q_index++;

    strcpy(question_bank[q_index].question, "Who is known as the 'Iron Lady'?");
    strcpy(question_bank[q_index].options[0], "Angela Merkel");
    strcpy(question_bank[q_index].options[1], "Margaret Thatcher");
    strcpy(question_bank[q_index].options[2], "Indira Gandhi");
    strcpy(question_bank[q_index].options[3], "Golda Meir");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Politics");
    q_index++;

    strcpy(question_bank[q_index].question, "Which country has the most time zones?");
    strcpy(question_bank[q_index].options[0], "USA");
    strcpy(question_bank[q_index].options[1], "Russia");
    strcpy(question_bank[q_index].options[2], "China");
    strcpy(question_bank[q_index].options[3], "Canada");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Politics");
    q_index++;

    strcpy(question_bank[q_index].question, "What is the term length for a US President?");
    strcpy(question_bank[q_index].options[0], "3 years");
    strcpy(question_bank[q_index].options[1], "4 years");
    strcpy(question_bank[q_index].options[2], "5 years");
    strcpy(question_bank[q_index].options[3], "6 years");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Politics");
    q_index++;

    strcpy(question_bank[q_index].question, "Which organization was formed in 1945 to promote world peace?");
    strcpy(question_bank[q_index].options[0], "NATO");
    strcpy(question_bank[q_index].options[1], "United Nations");
    strcpy(question_bank[q_index].options[2], "World Bank");
    strcpy(question_bank[q_index].options[3], "IMF");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Politics");
    q_index++;

    strcpy(question_bank[q_index].question, "What is the capital of Australia?");
    strcpy(question_bank[q_index].options[0], "Sydney");
    strcpy(question_bank[q_index].options[1], "Canberra");
    strcpy(question_bank[q_index].options[2], "Melbourne");
    strcpy(question_bank[q_index].options[3], "Perth");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Politics");
    q_index++;

    strcpy(question_bank[q_index].question, "How many permanent members are in the UN Security Council?");
    strcpy(question_bank[q_index].options[0], "4");
    strcpy(question_bank[q_index].options[1], "5");
    strcpy(question_bank[q_index].options[2], "6");
    strcpy(question_bank[q_index].options[3], "7");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Politics");
    q_index++;

    strcpy(question_bank[q_index].question, "Which political system has no single leader?");
    strcpy(question_bank[q_index].options[0], "Monarchy");
    strcpy(question_bank[q_index].options[1], "Democracy");
    strcpy(question_bank[q_index].options[2], "Dictatorship");
    strcpy(question_bank[q_index].options[3], "Oligarchy");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Politics");
    q_index++;

    strcpy(question_bank[q_index].question, "What does 'EU' stand for?");
    strcpy(question_bank[q_index].options[0], "Eastern Union");
    strcpy(question_bank[q_index].options[1], "European Union");
    strcpy(question_bank[q_index].options[2], "Economic Union");
    strcpy(question_bank[q_index].options[3], "English Union");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Politics");
    q_index++;

    strcpy(question_bank[q_index].question, "Which country has a maple leaf on its flag?");
    strcpy(question_bank[q_index].options[0], "USA");
    strcpy(question_bank[q_index].options[1], "Canada");
    strcpy(question_bank[q_index].options[2], "Australia");
    strcpy(question_bank[q_index].options[3], "New Zealand");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Politics");
    q_index++;

    strcpy(question_bank[q_index].question, "What is the minimum age to be US President?");
    strcpy(question_bank[q_index].options[0], "30");
    strcpy(question_bank[q_index].options[1], "35");
    strcpy(question_bank[q_index].options[2], "40");
    strcpy(question_bank[q_index].options[3], "45");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Politics");
    q_index++;

    strcpy(question_bank[q_index].question, "Which city is the headquarters of the United Nations?");
    strcpy(question_bank[q_index].options[0], "Geneva");
    strcpy(question_bank[q_index].options[1], "New York");
    strcpy(question_bank[q_index].options[2], "London");
    strcpy(question_bank[q_index].options[3], "Paris");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Politics");
    q_index++;

    strcpy(question_bank[q_index].question, "What does 'NATO' stand for?");
    strcpy(question_bank[q_index].options[0], "North American Treaty Organization");
    strcpy(question_bank[q_index].options[1], "North Atlantic Treaty Organization");
    strcpy(question_bank[q_index].options[2], "National Atlantic Treaty Organization");
    strcpy(question_bank[q_index].options[3], "Northern Atlantic Trade Organization");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Politics");
    q_index++;

    strcpy(question_bank[q_index].question, "Which document begins with 'We the People'?");
    strcpy(question_bank[q_index].options[0], "Declaration of Independence");
    strcpy(question_bank[q_index].options[1], "US Constitution");
    strcpy(question_bank[q_index].options[2], "Bill of Rights");
    strcpy(question_bank[q_index].options[3], "Magna Carta");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Politics");
    q_index++;

    strcpy(question_bank[q_index].question, "How many states are there in the United States?");
    strcpy(question_bank[q_index].options[0], "48");
    strcpy(question_bank[q_index].options[1], "50");
    strcpy(question_bank[q_index].options[2], "52");
    strcpy(question_bank[q_index].options[3], "54");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Politics");
    q_index++;

    // FASHION QUESTIONS (15 questions)
    strcpy(question_bank[q_index].question, "Which city is known as the fashion capital of the world?");
    strcpy(question_bank[q_index].options[0], "New York");
    strcpy(question_bank[q_index].options[1], "London");
    strcpy(question_bank[q_index].options[2], "Paris");
    strcpy(question_bank[q_index].options[3], "Milan");
    question_bank[q_index].correct_answer = 2;
    strcpy(question_bank[q_index].category, "Fashion");
    q_index++;

    strcpy(question_bank[q_index].question, "Which designer is famous for the 'little black dress'?");
    strcpy(question_bank[q_index].options[0], "Coco Chanel");
    strcpy(question_bank[q_index].options[1], "Christian Dior");
    strcpy(question_bank[q_index].options[2], "Yves Saint Laurent");
    strcpy(question_bank[q_index].options[3], "Giorgio Armani");
    question_bank[q_index].correct_answer = 0;
    strcpy(question_bank[q_index].category, "Fashion");
    q_index++;

    strcpy(question_bank[q_index].question, "What does 'haute couture' mean?");
    strcpy(question_bank[q_index].options[0], "Ready to wear");
    strcpy(question_bank[q_index].options[1], "High fashion");
    strcpy(question_bank[q_index].options[2], "Street fashion");
    strcpy(question_bank[q_index].options[3], "Vintage fashion");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Fashion");
    q_index++;

    strcpy(question_bank[q_index].question, "Which fashion magazine is known as the 'Bible of Fashion'?");
    strcpy(question_bank[q_index].options[0], "Elle");
    strcpy(question_bank[q_index].options[1], "Vogue");
    strcpy(question_bank[q_index].options[2], "Harper's Bazaar");
    strcpy(question_bank[q_index].options[3], "Marie Claire");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Fashion");
    q_index++;

    strcpy(question_bank[q_index].question, "Which luxury brand is famous for its red-soled shoes?");
    strcpy(question_bank[q_index].options[0], "Jimmy Choo");
    strcpy(question_bank[q_index].options[1], "Manolo Blahnik");
    strcpy(question_bank[q_index].options[2], "Christian Louboutin");
    strcpy(question_bank[q_index].options[3], "Prada");
    question_bank[q_index].correct_answer = 2;
    strcpy(question_bank[q_index].category, "Fashion");
    q_index++;

    strcpy(question_bank[q_index].question, "What is the traditional Scottish garment for men?");
    strcpy(question_bank[q_index].options[0], "Toga");
    strcpy(question_bank[q_index].options[1], "Kilt");
    strcpy(question_bank[q_index].options[2], "Sarong");
    strcpy(question_bank[q_index].options[3], "Kimono");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Fashion");
    q_index++;

    strcpy(question_bank[q_index].question, "Which fabric is made from silkworms?");
    strcpy(question_bank[q_index].options[0], "Cotton");
    strcpy(question_bank[q_index].options[1], "Silk");
    strcpy(question_bank[q_index].options[2], "Wool");
    strcpy(question_bank[q_index].options[3], "Linen");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Fashion");
    q_index++;

    strcpy(question_bank[q_index].question, "What is the name of the fashion event held twice a year in major cities?");
    strcpy(question_bank[q_index].options[0], "Fashion Show");
    strcpy(question_bank[q_index].options[1], "Fashion Week");
    strcpy(question_bank[q_index].options[2], "Fashion Festival");
    strcpy(question_bank[q_index].options[3], "Fashion Fair");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Fashion");
    q_index++;

    strcpy(question_bank[q_index].question, "Which accessory is Hermès most famous for?");
    strcpy(question_bank[q_index].options[0], "Watches");
    strcpy(question_bank[q_index].options[1], "Handbags");
    strcpy(question_bank[q_index].options[2], "Jewelry");
    strcpy(question_bank[q_index].options[3], "Sunglasses");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Fashion");
    q_index++;

    strcpy(question_bank[q_index].question, "What type of neckline is named after a boat?");
    strcpy(question_bank[q_index].options[0], "V-neck");
    strcpy(question_bank[q_index].options[1], "Boat neck");
    strcpy(question_bank[q_index].options[2], "Crew neck");
    strcpy(question_bank[q_index].options[3], "Turtle neck");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Fashion");
    q_index++;

    strcpy(question_bank[q_index].question, "Which pattern consists of intersecting lines?");
    strcpy(question_bank[q_index].options[0], "Polka dots");
    strcpy(question_bank[q_index].options[1], "Plaid");
    strcpy(question_bank[q_index].options[2], "Stripes");
    strcpy(question_bank[q_index].options[3], "Floral");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Fashion");
    q_index++;

    strcpy(question_bank[q_index].question, "What is the term for clothing that can be worn by either gender?");
    strcpy(question_bank[q_index].options[0], "Casual wear");
    strcpy(question_bank[q_index].options[1], "Unisex");
    strcpy(question_bank[q_index].options[2], "Formal wear");
    strcpy(question_bank[q_index].options[3], "Vintage");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Fashion");
    q_index++;

    strcpy(question_bank[q_index].question, "Which designer created the 'New Look' in 1947?");
    strcpy(question_bank[q_index].options[0], "Coco Chanel");
    strcpy(question_bank[q_index].options[1], "Christian Dior");
    strcpy(question_bank[q_index].options[2], "Yves Saint Laurent");
    strcpy(question_bank[q_index].options[3], "Givenchy");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Fashion");
    q_index++;

    strcpy(question_bank[q_index].question, "What is the most common closure for jeans?");
    strcpy(question_bank[q_index].options[0], "Buttons");
    strcpy(question_bank[q_index].options[1], "Zipper");
    strcpy(question_bank[q_index].options[2], "Velcro");
    strcpy(question_bank[q_index].options[3], "Laces");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Fashion");
    q_index++;

    strcpy(question_bank[q_index].question, "Which shoe style has a strap across the instep?");
    strcpy(question_bank[q_index].options[0], "Loafer");
    strcpy(question_bank[q_index].options[1], "Mary Jane");
    strcpy(question_bank[q_index].options[2], "Oxford");
    strcpy(question_bank[q_index].options[3], "Sneaker");
    question_bank[q_index].correct_answer = 1;
    strcpy(question_bank[q_index].category, "Fashion");
    q_index++;

    total_questions = q_index;
    printf("[+] Loaded %d questions across 8 categories!\n", total_questions);
}

// Display welcome screen
void display_welcome() {
    printf("===============================================\n");
    printf("   WELCOME TO QUIZILLIONAIRE: THE BRAIN BATTLE!\n");
    printf("===============================================\n");
    printf("\n[$] Test your knowledge in your favorite category!\n");
    printf("[>] Answer 15 questions to become the Quizillionaire!\n");
    printf("[!] Beat the timer and win amazing prizes!\n");
    printf("[*] NEW: Get a second chance if your first answer is wrong!\n\n");
}

// Display game rules
void display_rules() {
    clear_screen();
    printf("*** GAME RULES ***\n");
    printf("==================\n\n");

    printf("GAMEPLAY:\n");
    printf("* Choose your favorite category from 8 options\n");
    printf("* Answer 15 questions across 3 progressive stages\n");
    printf("* Questions are randomly shuffled for each player\n");
    printf("* Beat the timer for each question\n");
    printf("* NEW: Get ONE second chance per game if you answer wrong!\n\n");

    printf("SECOND CHANCE FEATURE:\n");
    printf("* If you get your first answer wrong, you get ONE more try\n");
    printf("* Can only be used ONCE during the entire game\n");
    printf("* Available across all stages\n");
    printf("* After using it, wrong answers will end the game\n\n");

    printf("STAGES & REWARDS:\n");
    printf("* Explorer Stage: 20 seconds per question, $10,000 prize\n");
    printf("* Challenger Stage: 25 seconds per question, $50,000 prize\n");
    printf("* Warrior Stage: 30 seconds per question, $100,000 prize + Helpline\n\n");

    printf("CATEGORIES (15 questions each):\n");
    printf("1. Bangla & Bengali  2. Film & Music\n");
    printf("3. Sports           4. History\n");
    printf("5. Science          6. Food & Cooking\n");
    printf("7. Politics         8. Fashion\n\n");

    printf("HELPLINE (Warrior Stage Only):\n");
    printf("* Removes 2 incorrect options\n");
    printf("* Can only be used once per game\n\n");

    printf("Press Enter to continue...");
    getchar();
    getchar();
}

// Display available categories
void display_categories() {
    clear_screen();
    printf("*** AVAILABLE CATEGORIES ***\n");
    printf("=============================\n\n");

    for(int i = 0; i < 8; i++) {
        printf("%d. %s (%d questions)\n", i+1, categories[i].name, categories[i].question_count);
    }

    printf("\nEach category contains 15 unique questions!\n");
    printf("Choose your category when starting a new game.\n\n");
    printf("Press Enter to continue...");
    getchar();
    getchar();
}

// Select category for the game
int select_category() {
    printf("\n*** SELECT CATEGORY ***\n");
    printf("=======================\n");

    for(int i = 0; i < 8; i++) {
        printf("%d. %s\n", i+1, categories[i].name);
    }

    int choice;
    do {
        printf("\nEnter your choice (1-8): ");
        scanf("%d", &choice);

        if(choice < 1 || choice > 8) {
            printf("[!] Invalid choice! Please select 1-8.\n");
        }
    } while(choice < 1 || choice > 8);

    return choice - 1; // Return 0-based index
}

// Start the main game
int start_game() {
    struct Player player;

    printf("\n*** Starting New Game! ***\n");
    printf("Enter your name: ");
    getchar(); // Clear buffer
    fgets(player.name, sizeof(player.name), stdin);
    player.name[strcspn(player.name, "\n")] = 0; // Remove newline

    // Select category
    int category_index = select_category();
    strcpy(player.selected_category, categories[category_index].name);

    player.current_stage = 0;
    player.prize_won = 0;
    player.questions_answered = 0;
    player.helpline_used = 0;
    player.second_chance_used = 0;

    shuffle_category_questions(category_index);

    printf("\n[*] Welcome %s! You selected: %s\n", player.name, player.selected_category);
    printf("Remember: You have ONE second chance if you get an answer wrong!\n");
    printf("Let's begin your journey to become a Quizillionaire!\n");

    // Play all three stages
    for (int stage = 0; stage < 3; stage++) {
        player.current_stage = stage;

        if (!play_stage(&player, stage, category_index)) {
            save_score(player);
            return 0; // Game over
        }

        // Update prize after completing stage
        player.prize_won = stages[stage].prize;

        if (stage < 2) {
            printf("\n[+] Stage %d completed! Moving to %s\n",
                   stage + 1, stages[stage + 1].name);
            printf("Press Enter to continue...");
            getchar();
        }
    }

    // Player won the entire game!
    save_score(player);
    return 1;
}

// Play a specific stage
int play_stage(struct Player *player, int stage_num, int category_index) {
    display_stage_info(stage_num);

    int start_question = categories[category_index].start_index + (stage_num * 5);

    for (int q = 0; q < stages[stage_num].questions_count; q++) {
        int question_index = start_question + q;

        display_progress(q + 1, stages[stage_num].questions_count);

        int helpline_available = (stage_num == 2 && !player->helpline_used);

        if (!ask_question(question_bank[question_index],
                         stages[stage_num].time_limit,
                         helpline_available, player)) {
            return 0; // Wrong answer or timeout
        }

        player->questions_answered++;
        printf("\n[+] Correct! Well done!\n");

        if (q < stages[stage_num].questions_count - 1) {
            printf("Press Enter for next question...");
            getchar();
        }
    }

    return 1; // Stage completed successfully
}

// Ask a single question with second chance feature
int ask_question(struct Question q, int time_limit, int helpline_available, struct Player *player) {
    printf("\n==================================================\n");
    printf("Category: %s\n", q.category);
    printf("Time Limit: %d seconds\n", time_limit);
    if (!player->second_chance_used) {
        printf("Second Chance: AVAILABLE\n");
    } else {
        printf("Second Chance: USED\n");
    }
    printf("==================================================\n");
    printf("\n[?] %s\n\n", q.question);

    // Display options
    for (int i = 0; i < 4; i++) {
        printf("%c) %s\n", 'A' + i, q.options[i]);
    }

    if (helpline_available) {
        printf("\n[H] Type 'H' to use helpline (removes 2 wrong options)\n");
    }

    printf("\nYour answer (A/B/C/D): ");

    char answer;
    time_t start_time = time(NULL);

    // Simple input with basic timeout simulation
    scanf(" %c", &answer);
    answer = toupper(answer);

    // Check for helpline usage
    if (answer == 'H' && helpline_available) {
        use_helpline(&q);
        player->helpline_used = 1;
        printf("\nYour answer after helpline (A/B/C/D): ");
        scanf(" %c", &answer);
        answer = toupper(answer);
    }

    // Simulate timeout check (simplified)
    time_t end_time = time(NULL);
    if (end_time - start_time > time_limit) {
        printf("\n[!] Time's up! You took too long to answer.\n");
        return 0;
    }

    // Validate input
    if (answer < 'A' || answer > 'D') {
        printf("\n[X] Invalid input! Game over.\n");
        return 0;
    }

    // Check answer
    int selected = answer - 'A';
    if (selected == q.correct_answer) {
        return 1; // Correct answer
    } else {
        // Wrong answer - check if second chance is available
        if (!player->second_chance_used) {
            printf("\n[!] Wrong answer! But you have a SECOND CHANCE!\n");
            printf("The correct answer was %c) %s\n",
                   'A' + q.correct_answer, q.options[q.correct_answer]);

            player->second_chance_used = 1;

            printf("\n*** SECOND CHANCE ACTIVATED! ***\n");
            printf("This is your ONLY second chance in the entire game!\n");
            printf("Choose carefully - if you're wrong again, the game ends!\n\n");

            // Show the question again
            printf("[?] %s\n\n", q.question);
            for (int i = 0; i < 4; i++) {
                printf("%c) %s\n", 'A' + i, q.options[i]);
            }

            printf("\nYour FINAL answer (A/B/C/D): ");
            scanf(" %c", &answer);
            answer = toupper(answer);

            // Validate second chance input
            if (answer < 'A' || answer > 'D') {
                printf("\n[X] Invalid input! Game over.\n");
                return 0;
            }

            // Check second chance answer
            selected = answer - 'A';
            if (selected == q.correct_answer) {
                printf("\n[+] CORRECT! You used your second chance wisely!\n");
                printf("Remember: No more second chances for the rest of the game.\n");
                return 1; // Correct on second try
            } else {
                printf("\n[X] Wrong again! The correct answer was %c) %s\n",
                       'A' + q.correct_answer, q.options[q.correct_answer]);
                printf("You've used your second chance. Game over!\n");
                return 0;
            }
        } else {
            // No second chance available
            printf("\n[X] Wrong answer! The correct answer was %c) %s\n",
                   'A' + q.correct_answer, q.options[q.correct_answer]);
            printf("You already used your second chance. Game over!\n");
            return 0;
        }
    }
}

// Shuffle questions within a specific category
void shuffle_category_questions(int category_index) {
    int start = categories[category_index].start_index;
    int count = categories[category_index].question_count;

    for (int i = start + count - 1; i > start; i--) {
        int j = start + (rand() % (i - start + 1));

        // Swap questions[i] and questions[j]
        struct Question temp = question_bank[i];
        question_bank[i] = question_bank[j];
        question_bank[j] = temp;
    }
    printf("[~] %s questions shuffled randomly!\n", categories[category_index].name);
}

// Use helpline feature
void use_helpline(struct Question *q) {
    printf("\n*** HELPLINE ACTIVATED! ***\n");
    printf("Removing 2 incorrect options...\n\n");

    int removed = 0;
    for (int i = 0; i < 4 && removed < 2; i++) {
        if (i != q->correct_answer) {
            printf("[X] Option %c removed\n", 'A' + i);
            removed++;
        }
    }

    printf("\nRemaining options:\n");
    for (int i = 0; i < 4; i++) {
        if (i == q->correct_answer) {
            printf("%c) %s\n", 'A' + i, q->options[i]);
        } else {
            // Show only one wrong option
            static int shown_wrong = 0;
            if (!shown_wrong) {
                printf("%c) %s\n", 'A' + i, q->options[i]);
                shown_wrong = 1;
            }
        }
    }
}

// Display stage information
void display_stage_info(int stage_num) {
    clear_screen();
    printf("\n*** %s ***\n", stages[stage_num].name);
    printf("========================================\n");
    printf("Prize: $%d\n", stages[stage_num].prize);
    printf("Time per question: %d seconds\n", stages[stage_num].time_limit);
    printf("Questions: %d\n", stages[stage_num].questions_count);
    if (stages[stage_num].has_helpline) {
        printf("Helpline available!\n");
    }
    printf("========================================\n");
    printf("Press Enter to start...");
    getchar();
}

// Display progress
void display_progress(int current, int total) {
    printf("\nProgress: Question %d of %d\n", current, total);
    printf("Progress: [");
    int progress = (current * 20) / total;
    for (int i = 0; i < 20; i++) {
        if (i < progress) printf("#");
        else printf("-");
    }
    printf("] %d%%\n", (current * 100) / total);
}

// Save player score to file
void save_score(struct Player player) {
    FILE *fp = fopen("leaderboard.txt", "a");
    if (fp != NULL) {
        fprintf(fp, "%s,%s,%d,%d,%d,%s\n",
                player.name, player.selected_category, player.current_stage + 1,
                player.prize_won, player.questions_answered,
                player.second_chance_used ? "Used" : "Not Used");
        fclose(fp);
        printf("[+] Score saved to leaderboard!\n");
    } else {
        printf("[!] Could not save score to file.\n");
    }
}

// Display leaderboard
void display_leaderboard() {
    clear_screen();
    printf("*** HALL OF FAME ***\n");
    printf("====================\n\n");

    FILE *fp = fopen("leaderboard.txt", "r");
    if (fp == NULL) {
        printf("No scores recorded yet. Be the first to play!\n");
        printf("Press Enter to continue...");
        getchar();
        getchar();
        return;
    }

    char name[50], category[50], second_chance[20];
    int stage, prize, questions;
    int rank = 1;

    printf("Rank | Player Name      | Category         | Stage | Prize Won  | Questions | 2nd Chance\n");
    printf("-----|------------------|------------------|-------|------------|-----------|------------\n");

    while (fscanf(fp, "%49[^,],%49[^,],%d,%d,%d,%19[^\n]\n", name, category, &stage, &prize, &questions, second_chance) == 6) {
        printf("%-4d | %-16s | %-16s | %-5d | $%-9d | %-9d | %s\n",
               rank++, name, category, stage, prize, questions, second_chance);
    }

    fclose(fp);
    printf("\nPress Enter to continue...");
    getchar();
    getchar();
}

// Clear screen (cross-platform)
void clear_screen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}
