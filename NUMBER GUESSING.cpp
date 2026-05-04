#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <random>
#include <chrono>
#include <vector>
#include <algorithm>
#include <cctype>
#include <fstream>

using namespace std;

class AdvancedGuessingGame {
private:
    class SecureRNG {
        mt19937 engine;
    public:
        SecureRNG() : engine(random_device{}()) {}
        int generate(int min = 1, int max = 100) {
            uniform_int_distribution<int> dist(min, max);
            return dist(engine);
        }
    };

    SecureRNG rng;
    vector<int> history;
    string historyFile;
    int target;
    int attempts;
    chrono::steady_clock::time_point startTime;
    int minPossible, maxPossible;

    string getHint(int guess) const {
        if (guess == target) return "🎉 CORRECT!";
        if (guess < target) return "📈 Too Low! (> " + to_string(guess) + ")";
        return "📉 Too High! (< " + to_string(guess) + ")";
    }

    string getSmartHint() const {
        if (attempts >= 5) {
            return "💡 Range: " + to_string(minPossible) + "-" + to_string(maxPossible);
        }
        return "";
    }

    void setupStorage() {
        historyFile = "game_scores.txt";
        cout << "💾 Scores: " << historyFile << "\n";
    }

    void loadHistory() {
        setupStorage();
        ifstream file(historyFile);
        if (!file.is_open()) {
            cout << "📝 New player!\n";
            return;
        }
        
        history.clear();
        int score;
        while (file >> score) {
            if (score >= 1 && score <= 100) history.push_back(score);
        }
        file.close();
        cout << "✅ Loaded " << history.size() << " games\n";
    }
    
    bool saveHistory() {
        ofstream file(historyFile);
        if (!file.is_open()) return false;
        for (int score : history) file << score << '\n';
        file.close();
        return true;
    }

    bool readGuess(int& guess) {
        if (!(cin >> guess)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "❌ Number 1-100!\n";
            return false;
        }
        if (guess < 1 || guess > 100) {
            cout << "❌ 1-100 only!\n";
            return false;
        }
        return true;
    }

public:
    AdvancedGuessingGame() : minPossible(1), maxPossible(100) {
        loadHistory();
    }
    
    ~AdvancedGuessingGame() {
        if (!history.empty()) saveHistory();
    }

    // FIXED: Made public!
    void play() {
        cout << "\n" << string(50, '=') << "\n";
        cout << "     🎯 SMART GUESSING GAME 🎯\n";
        cout << "     Hints after 5 tries!\n";
        cout << string(50, '=') << "\n\n";

        newGame();
        
        while (true) {
            cout << "\n🔢 #" << (attempts + 1) << ": ";
            int guess;
            
            if (!readGuess(guess)) continue;
            
            if (guess < target) minPossible = max(minPossible, guess + 1);
            else if (guess > target) maxPossible = min(maxPossible, guess - 1);
            
            attempts++;
            cout << "  " << getHint(guess) << "\n";
            
            if (attempts >= 5) cout << "  " << getSmartHint() << "\n";
            
            if (guess == target) {
                endGame();
                break;
            }
        }
    }

private:
    void newGame() {
        target = rng.generate();
        attempts = 0;
        startTime = chrono::steady_clock::now();
        minPossible = 1;
        maxPossible = 100;
        cout << "💡 Guess 1-100 (hints after 5 tries)\n";
    }
    
    void endGame() {
        auto duration = chrono::duration_cast<chrono::milliseconds>(
            chrono::steady_clock::now() - startTime);
        
        history.push_back(attempts);
        bool saved = saveHistory();
        
        cout << "\n" << string(50, '*') << "\n";
        cout << "        🏆 YOU WIN! 🏆\n";
        cout << string(50, '*') << "\n";
        cout << "🎯 Target: " << target << "\n";
        cout << "⚡ Score: " << attempts << " tries\n";
        cout << "⏱️ Time: " << duration.count() << "ms\n";
        
        string rank = (attempts <= 3) ? "🌟 LEGEND" :
                     (attempts <= 5) ? "🥇 EXPERT" :
                     (attempts <= 7) ? "🥈 MASTER" : "⭐ GOOD";
        cout << "🏅 " << rank << "\n\n";
        
        if (!history.empty()) {
            double avg = accumulate(history.begin(), history.end(), 0.0) / history.size();
            cout << "📊 STATS:\n";
            cout << " Games: " << history.size() 
                 << " | Best: " << *min_element(history.begin(), history.end())
                 << " | Avg: " << fixed << setprecision(1) << avg << "\n";
            cout << (saved ? "✅" : "⚠️") << " Saved!\n";
        }
        cout << string(50, '=') << "\n";
    }
};

int main() {
    cout << "🚀 Smart Guessing Game - With Hints!\n\n";
    
    AdvancedGuessingGame game;
    
    while (true) {
        game.play();
        
        cout << "\nAgain? (y/n): ";
        char again;
        cin >> again;
        cin.ignore();
        if (tolower(again) != 'y') break;
    }
    
    cout << "\n🎮 Thanks for playing!\n";
    return 0;
}