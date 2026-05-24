#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <windows.h>
#include <algorithm>
using namespace std;

// COLORS 
HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

void setBlue()     { SetConsoleTextAttribute(console, 9);  }
void setWhite()    { SetConsoleTextAttribute(console, 15); }
void setRed()      { SetConsoleTextAttribute(console, 12); }
void setCyan()     { SetConsoleTextAttribute(console, 11); }
void setYellow()   { SetConsoleTextAttribute(console, 14); }
void setMagenta()  { SetConsoleTextAttribute(console, 13); }
void setGreen()    { SetConsoleTextAttribute(console, 10); }
void resetColor()  { SetConsoleTextAttribute(console, 15); }
void setTheme()    { system("color 0F"); } 

void printBorder() {
    setBlue();
    cout << "  ============================================" << endl;
    resetColor();
}

void printTitle(string t) {
    setBlue();   cout << "  ||  ";
    setCyan();   cout << t << endl;
    resetColor();
}

void printOption(string o) {
    setBlue();   cout << "  ||  ";
    setWhite();  cout << o << endl;
    resetColor();
}

void printError(string m) {
    setRed();    cout << "  !! " << m << endl; resetColor();
}

void printSuccess(string m) {
    setYellow(); cout << "  >> " << m << endl; resetColor();
}

void printInfo(string m) {
    setCyan();   cout << "  ** " << m << endl; resetColor();
}

// BIG ASCII TITLE
void printBigTitle() {
    system("cls");
    cout << endl;
    setBlue();
    cout << "  ***********************************************" << endl;
    setCyan();
    cout << "  *                                             *" << endl;
    setMagenta();
    cout << "  *             H  A  N  G  M  A  N             *" << endl;
    setYellow();
    cout << "  *         G U E S S   T H E   W O R D         *" << endl;
    setRed();
    cout << "  *            A L I' S  A R C A D E            *" << endl;
    setCyan();
    cout << "  *                                             *" << endl;
    setBlue();
    cout << "  ***********************************************" << endl;

    setCyan();
    cout << endl;
    resetColor();
}

// HANGMAN ASCII ART 
void drawHangman(int wrong) {
    setWhite();
    cout << "\n  +---+" << endl;
    cout << "  |   |" << endl;

    // head
    if (wrong >= 1) { setYellow(); }
    cout << "  |   " << (wrong >= 1 ? "O" : " ") << endl;

    // body
    if (wrong >= 2) { setCyan(); }
    cout << "  |  ";
    if (wrong >= 3) { setRed(); cout << "/"; } else cout << " ";
    if (wrong >= 2) { setCyan(); cout << "|"; } else cout << " ";
    if (wrong >= 4) { setRed(); cout << "\\"; } else cout << " ";
    cout << endl;

    // legs
    cout << "  |  ";
    if (wrong >= 5) { setRed(); cout << "/"; } else cout << " ";
    cout << " ";
    if (wrong >= 6) { setRed(); cout << "\\"; } else cout << " ";
    cout << endl;

    setWhite();
    cout << "  |" << endl;
    cout << "  ========" << endl;
    resetColor();
}

// FILE HANDLER 
class FileHandler {
public:
    static void saveUser(string username, string password) {
        ofstream file("hangman_players.txt", ios::app);
        if (file.is_open()) {
            file << username << " " << password << endl;
            file.close();
        }
    }

    static bool userExists(string username) {
        ifstream file("hangman_players.txt");
        string u, p;
        while (file >> u >> p) {
            if (u == username) { file.close(); return true; }
        }
        file.close();
        return false;
    }

    static bool validateLogin(string username, string password) {
        ifstream file("hangman_players.txt");
        string u, p;
        while (file >> u >> p) {
            if (u == username && p == password) { file.close(); return true; }
        }
        file.close();
        return false;
    }

    static void saveHighScore(string username, int score) {
        vector<pair<string,int>> scores;
        ifstream fin("hangman_scores.txt");
        string u; int s;
        bool found = false;
        while (fin >> u >> s) {
            if (u == username) {
                scores.push_back({u, max(s, score)});
                found = true;
            } else {
                scores.push_back({u, s});
            }
        }
        fin.close();
        if (!found) scores.push_back({username, score});
        ofstream fout("hangman_scores.txt");
        for (int i = 0; i < scores.size(); i++)
            fout << scores[i].first << " " << scores[i].second << endl;
        fout.close();
    }

    static void showHighScores() {
        ifstream file("hangman_scores.txt");
        string u; int s;
        printBorder();
        printTitle("         HIGH SCORES");
        printBorder();
        int rank = 1;
        bool empty = true;
        while (file >> u >> s) {
            setYellow();
            cout << "  " << rank++ << ".  " << u << "  -  " << s << " points" << endl;
            empty = false;
        }
        if (empty) printInfo("No scores yet!");
        file.close();
        printBorder();
        resetColor();
    }
};

// WORD 
class Word {
private:
    string word;
    string category;
    string hint;

public:
    Word(string w, string c, string h) {
        word     = w;
        category = c;
        hint     = h;
    }

    string getWord()     { return word; }
    string getCategory() { return category; }
    string getHint()     { return hint; }
};

// BASE GAME (ABSTRACT) 
class BaseGame {
public:
    virtual void play() = 0;
    virtual void displayStatus() = 0;
    virtual ~BaseGame() {}
};

// PLAYER
class Player {
private:
    string username;
    int score;
    int gamesPlayed;
    int gamesWon;
    vector<char> guessedLetters;

public:
    Player(string u) {
        username    = u;
        score       = 0;
        gamesPlayed = 0;
        gamesWon    = 0;
    }

    string getUsername()   { return username; }
    int getScore()         { return score; }
    int getGamesPlayed()   { return gamesPlayed; }
    int getGamesWon()      { return gamesWon; }

    void addScore(int s)   { score += s; }
    void incrementPlayed() { gamesPlayed++; }
    void incrementWon()    { gamesWon++; }
    void clearGuesses()    { guessedLetters.clear(); }

    bool hasGuessed(char c) {
        return find(guessedLetters.begin(), guessedLetters.end(), c)
               != guessedLetters.end();
    }

    void addGuess(char c)  { guessedLetters.push_back(c); }

    vector<char> getGuesses() { return guessedLetters; }

    void displayStats() {
        printBorder();
        printTitle("       PLAYER STATS");
        printBorder();
        setBlue();  cout << "  ||  "; setWhite();
        cout << "Username     : " << username << endl;
        setBlue();  cout << "  ||  "; setYellow();
        cout << "Score        : " << score << endl;
        setBlue();  cout << "  ||  "; setCyan();
        cout << "Games Played : " << gamesPlayed << endl;
        setBlue();  cout << "  ||  "; setGreen();
        cout << "Games Won    : " << gamesWon << endl;
        printBorder();
        resetColor();
    }
};

// HANGMAN GAME
class HangmanGame : public BaseGame {
private:
    Player* player;
    Word*   currentWord;
    string  displayWord;
    int     wrongGuesses;
    int     maxWrong;
    bool    gameWon;
    bool    gameLost;
    vector<Word> wordBank;

    void setupWordBank() {
        wordBank.push_back(Word("ELEPHANT",   "Animals",   "Large animal with a trunk"));
        wordBank.push_back(Word("PENGUIN",    "Animals",   "Black and white bird that cannot fly"));
        wordBank.push_back(Word("CROCODILE",  "Animals",   "Large reptile found in rivers"));
        wordBank.push_back(Word("GIRAFFE",    "Animals",   "Tallest animal on earth"));
        wordBank.push_back(Word("DOLPHIN",    "Animals",   "Intelligent marine mammal"));
        wordBank.push_back(Word("PAKISTAN",   "Countries", "Country of pure people"));
        wordBank.push_back(Word("AUSTRALIA",  "Countries", "Country and a continent both"));
        wordBank.push_back(Word("BRAZIL",     "Countries", "Largest country in South America"));
        wordBank.push_back(Word("JAPAN",      "Countries", "Land of the rising sun"));
        wordBank.push_back(Word("CANADA",     "Countries", "Country with maple leaf flag"));
        wordBank.push_back(Word("CRICKET",    "Sports",    "Pakistan's favourite sport"));
        wordBank.push_back(Word("FOOTBALL",   "Sports",    "Most popular sport in the world"));
        wordBank.push_back(Word("BADMINTON",  "Sports",    "Played with a shuttlecock"));
        wordBank.push_back(Word("SWIMMING",   "Sports",    "Done in water"));
        wordBank.push_back(Word("BASKETBALL", "Sports",    "Played with a hoop"));
        wordBank.push_back(Word("PYTHON",     "Tech",      "Popular programming language"));
        wordBank.push_back(Word("KEYBOARD",   "Tech",      "Used to type on computer"));
        wordBank.push_back(Word("ALGORITHM",  "Tech",      "Step by step problem solving method"));
        wordBank.push_back(Word("DATABASE",   "Tech",      "Stores organised data"));
        wordBank.push_back(Word("COMPILER",   "Tech",      "Converts code to machine language"));
        wordBank.push_back(Word("BIRYANI",    "Food",      "Pakistani favourite rice dish"));
        wordBank.push_back(Word("PIZZA",      "Food",      "Italian dish with cheese and toppings"));
        wordBank.push_back(Word("CHOCOLATE",  "Food",      "Sweet brown treat"));
        wordBank.push_back(Word("MANGO",      "Food",      "King of fruits"));
        wordBank.push_back(Word("BURGER",     "Food",      "Fast food with bun and patty"));
    }

    void pickWord(string category) {
        vector<Word> filtered;
        for (int i = 0; i < wordBank.size(); i++) {
            if (category == "Random" || wordBank[i].getCategory() == category)
                filtered.push_back(wordBank[i]);
        }
        int idx = rand() % filtered.size();
        currentWord = new Word(filtered[idx]);
        displayWord = "";
        for (int i = 0; i < currentWord->getWord().size(); i++)
            displayWord += "_ ";
    }

    void updateDisplayWord() {
        displayWord = "";
        string w = currentWord->getWord();
        for (int i = 0; i < w.size(); i++) {
            if (player->hasGuessed(w[i]))
                displayWord += w[i];
            else
                displayWord += "_";
            displayWord += " ";
        }
    }

    bool isWordGuessed() {
        string w = currentWord->getWord();
        for (int i = 0; i < w.size(); i++) {
            if (!player->hasGuessed(w[i])) return false;
        }
        return true;
    }

public:
    HangmanGame(Player* p) {
        player       = p;
        currentWord  = nullptr;
        wrongGuesses = 0;
        maxWrong     = 6;
        gameWon      = false;
        gameLost     = false;
        setupWordBank();
    }

    void displayStatus() {
        system("cls");
        printBorder();
        printTitle("           HANGMAN GAME");
        printTitle("  Player: " + player->getUsername() +
                   "   Score: " + to_string(player->getScore()));
        printBorder();

        drawHangman(wrongGuesses);

        cout << endl;
        setCyan();
        cout << "  Word     :  ";
        setWhite();
        cout << displayWord << endl;

        setBlue();
        cout << "  Category :  ";
        setYellow();
        cout << currentWord->getCategory() << endl;

        setBlue();
        cout << "  Lives    :  ";
        if (maxWrong - wrongGuesses <= 2) setRed();
        else setGreen();
        cout << (maxWrong - wrongGuesses) << " / " << maxWrong << endl;

        setBlue();
        cout << "  Guessed  :  ";
        vector<char> guesses = player->getGuesses();
        for (int i = 0; i < guesses.size(); i++) {
            string w = currentWord->getWord();
            bool correct = false;
            for (int j = 0; j < w.size(); j++)
                if (w[j] == guesses[i]) correct = true;
            if (correct) { setGreen(); }
            else         { setRed();   }
            cout << guesses[i] << " ";
        }
        cout << endl;
        printBorder();
        resetColor();
    }

    void play() {
        system("cls");
        printBigTitle();
        printBorder();
        printTitle("      CHOOSE CATEGORY");
        printBorder();
        printOption("  1. Animals");
        printOption("  2. Countries");
        printOption("  3. Sports");
        printOption("  4. Technology");
        printOption("  5. Food");
        printOption("  6. Random");
        printBorder();
        setWhite();
        cout << "  Your choice: ";
        int cat; cin >> cat; cin.ignore();

        string category;
        if      (cat == 1) category = "Animals";
        else if (cat == 2) category = "Countries";
        else if (cat == 3) category = "Sports";
        else if (cat == 4) category = "Tech";
        else if (cat == 5) category = "Food";
        else               category = "Random";

        wrongGuesses = 0;
        gameWon      = false;
        gameLost     = false;
        player->clearGuesses();
        pickWord(category);
        player->incrementPlayed();

        while (!gameWon && !gameLost) {
            displayStatus();

            setWhite();
            cout << "\n  Enter a letter (or HINT): ";
            string input; cin >> input; cin.ignore();

            for (int i = 0; i < input.size(); i++)
                input[i] = toupper(input[i]);

            if (input == "HINT") {
                printInfo("Hint: " + currentWord->getHint());
                cout << "  Press Enter to continue...";
                cin.ignore();
                continue;
            }

            if (input.size() != 1 || !isalpha(input[0])) {
                printError("Please enter a single letter!");
                cout << "  Press Enter to continue...";
                cin.ignore();
                continue;
            }

            char guess = input[0];

            if (player->hasGuessed(guess)) {
                printError("Already guessed that letter!");
                cout << "  Press Enter to continue...";
                cin.ignore();
                continue;
            }

            player->addGuess(guess);

            string w = currentWord->getWord();
            bool correct = false;
            for (int i = 0; i < w.size(); i++)
                if (w[i] == guess) correct = true;

            if (correct) {
                printSuccess("Correct guess!");
                updateDisplayWord();
                if (isWordGuessed()) gameWon = true;
            } else {
                wrongGuesses++;
                printError("Wrong! Lives left: " + to_string(maxWrong - wrongGuesses));
                if (wrongGuesses >= maxWrong) gameLost = true;
            }

            if (!gameWon && !gameLost) {
                cout << "  Press Enter to continue...";
                cin.ignore();
            }
        }

        displayStatus();

        if (gameWon) {
            int points = (maxWrong - wrongGuesses) * 10 + 20;
            player->addScore(points);
            player->incrementWon();
            FileHandler::saveHighScore(player->getUsername(), player->getScore());
            setYellow();
            cout << "\n  *** CONGRATULATIONS! YOU WIN! ***" << endl;
            setGreen();
            cout << "  The word was : " << currentWord->getWord() << endl;
            setYellow();
            cout << "  Points earned: " << points << endl;
            resetColor();
        } else {
            setRed();
            cout << "\n  *** GAME OVER! ***" << endl;
            setWhite();
            cout << "  The word was: " << currentWord->getWord() << endl;
            resetColor();
        }

        delete currentWord;
        currentWord = nullptr;

        cout << "\n  Press Enter to continue...";
        cin.ignore();
    }

    ~HangmanGame() {
        if (currentWord != nullptr)
            delete currentWord;
    }
};

// MAIN 
int main() {
    srand(time(0));
    setTheme();

    bool loggedIn = false;
    string username, password;

    while (!loggedIn) {
        int choice;

        printBigTitle();
        printBorder();
        printOption("  1. Sign Up");
        printOption("  2. Login");
        printOption("  3. High Scores");
        printOption("  4. Exit");
        printBorder();
        setWhite();
        cout << "  Enter your choice: ";
        cin >> choice; cin.ignore();
        resetColor();

        if (choice == 1) {
            printBorder();
            printTitle("          SIGN UP");
            printBorder();
            setWhite();
            cout << "  Enter Username: ";
            getline(cin, username);
            cout << "  Enter Password: ";
            getline(cin, password);
            if (FileHandler::userExists(username)) {
                printError("Username already exists!");
            } else {
                FileHandler::saveUser(username, password);
                printSuccess("Account created! Please login.");
            }
            cout << "\n  Press Enter to continue...";
            cin.ignore();

        } else if (choice == 2) {
            printBorder();
            printTitle("           LOGIN");
            printBorder();
            setWhite();
            cout << "  Enter Username: ";
            getline(cin, username);
            cout << "  Enter Password: ";
            getline(cin, password);
            if (FileHandler::validateLogin(username, password)) {
                printSuccess("Welcome, " + username + "!");
                loggedIn = true;
            } else {
                printError("Invalid username or password!");
                cout << "\n  Press Enter to continue...";
                cin.ignore();
            }

        } else if (choice == 3) {
            FileHandler::showHighScores();
            cout << "\n  Press Enter to continue...";
            cin.ignore();

        } else if (choice == 4) {
            printSuccess("Goodbye!");
            return 0;

        } else {
            printError("Invalid choice!");
            cout << "\n  Press Enter to continue...";
            cin.ignore();
        }
    }

    Player player(username);
    HangmanGame game(&player);

    int choice;
    do {
        printBigTitle();
        printBorder();
        printTitle("    Welcome,  " + username + "!");
        printBorder();
        printOption("  1. Play Game");
        printOption("  2. View My Stats");
        printOption("  3. High Scores");
        printOption("  4. Logout");
        printBorder();
        setWhite();
        cout << "  Enter your choice: ";
        cin >> choice; cin.ignore();
        resetColor();

        if (choice == 1) {
            game.play();
        } else if (choice == 2) {
            player.displayStats();
            cout << "\n  Press Enter to continue...";
            cin.ignore();
        } else if (choice == 3) {
            FileHandler::showHighScores();
            cout << "\n  Press Enter to continue...";
            cin.ignore();
        } else if (choice == 4) {
            FileHandler::saveHighScore(username, player.getScore());
            printSuccess("Logged out! Goodbye!");
        } else {
            printError("Invalid choice!");
        }

    } while (choice != 4);

    return 0;
}