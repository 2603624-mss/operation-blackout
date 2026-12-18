//  OPERATION BLACKOUT  - 
//  HOW TO COMPILE AND RUN
//      g++ operation_blackout.cpp -o blackout
//      ./blackout              (on Windows:  blackout.exe)

#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <cctype>

using namespace std;

int    lives      = 3;
int    score      = 0;
string fragments  = "";
string playerName = "Agent";

const string SCORE_FILE = "scoreboard.txt";

string toUpper(string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        s[i] = toupper(s[i]);
    }
    return s;
}

string ask(string question) {
    string answer;
    cout << question;
    if (!getline(cin, answer)) {
        cout << "\nInput closed. Goodbye.\n";
        exit(0);
    }
    return answer;
}

void showStatus() {
    cout << "\n[ AGENT: " << playerName << " | LIVES: ";

    for (int i = 0; i < 3; i++) {
        if (i < lives) cout << "#";
        else           cout << "-";
    }

    cout << " | SCORE: " << score << " | FRAGMENTS: ";

    for (int i = 0; i < 5; i++) {
        if (i < (int)fragments.length()) cout << fragments[i] << " ";
        else                             cout << "_ ";
    }
    cout << "]\n\n";
}

void loseLife() {
    lives = lives - 1;
    cout << "  [-1 LIFE] Lives left: " << lives << "\n";
}

void shadowSays(string message) {
    cout << "SHADOW-7: " << message << "\n";
}

void revealFragment(char letter) {
    fragments = fragments + letter;
    cout << "\n>>> FRAGMENT RECOVERED: [ " << letter << " ] <<<\n";
    cout << "Collected so far: " << fragments << "\n";
    ask("\nPress Enter to continue...");
}

// LEVEL 1 - PHISHING EMAILS
void level1Phishing() {
    showStatus();
    cout << "=== LEVEL 1 - THE POISONED INBOX ===\n";
    cout << "Three emails hit the SOC inbox. Which ones are traps?\n\n";
    shadowSays("Go on, click something. I dare you.");

    string sender[3] = {
        "security@paypa1-support.com",
        "exams@airuni.edu.pk",
        "ceo@company-mail.net"
    };
    string body[3] = {
        "Your account is LOCKED! Verify now at http://paypa1-verify.xyz within 1 hour!",
        "Mid-term datesheet attached. Regards, Examination Office.",
        "URGENT: buy 5 gift cards and email me the codes. Do not call me, I am in a meeting."
    };
    string answer[3] = {"P", "S", "P"};
    string why[3] = {
        "Phishing! 'paypa1' uses the number 1 instead of the letter l, and fake urgency is a classic trick.",
        "Safe. Known sender domain, no pressure, no suspicious link.",
        "Phishing! CEO fraud: urgency, secrecy and gift cards are the red flags."
    };

    for (int i = 0; i < 3; i++) {
        cout << "\n--- EMAIL " << (i + 1) << " ---\n";
        cout << "From: " << sender[i] << "\n";
        cout << body[i] << "\n\n";

        string a = toUpper(ask("Is it Phishing (P) or Safe (S)? "));
        while (a != "P" && a != "S") {
            a = toUpper(ask("Please type P or S: "));
        }

        if (a == answer[i]) {
            score = score + 100;
            cout << "  [+100] Correct!\n";
        } else {
            cout << "  Wrong call!\n";
            loseLife();
            if (lives <= 0) return;
        }
        cout << why[i] << "\n";
    }
    revealFragment('A');
}

// LEVEL 2 - CAESAR CIPHER
void level2Cipher() {
    showStatus();
    cout << "=== LEVEL 2 - THE INTERCEPTED MESSAGE ===\n";
    cout << "A word was encrypted with a Caesar cipher (every letter shifted forward).\n\n";
    shadowSays("Nobody can read my messages. Nobody.");

    string cipher = "ILUHZDOO";
    string plain  = "FIREWALL";

    cout << "Encrypted word: " << cipher << "\n";
    cout << "You have 3 attempts. Type HINT for a clue (-50 points).\n\n";

    bool solved   = false;
    bool hintUsed = false;
    int  attempt  = 1;

    while (attempt <= 3 && solved == false) {
        string guess = toUpper(ask("Attempt " + to_string(attempt) + "/3 > "));

        if (guess == "HINT") {
            if (hintUsed == false) {
                score = score - 50;
                hintUsed = true;
            }
            cout << "Clue: shift every letter 3 places BACK. (D->A, E->B, F->C)\n";
        } else if (guess == plain) {
            solved = true;
        } else {
            cout << "  Gibberish. Wrong decryption.\n";
            attempt = attempt + 1;
        }
    }

    if (solved) {
        int bonus = 200 - (attempt - 1) * 50;
        score = score + bonus;
        cout << "  [+" << bonus << "] Decrypted! The target is the FIREWALL.\n";
    } else {
        loseLife();
        cout << "The answer was " << plain << ".\n";
        if (lives <= 0) return;
    }
    cout << "Lesson: a Caesar cipher has only 25 possible shifts, so it is easy to brute-force.\n";
    revealFragment('E');
}

// LEVEL 3 - THE VAULT (guess the secret code, like the game Mastermind)
void level3Vault() {
    showStatus();
    cout << "=== LEVEL 3 - THE VAULT ===\n";
    cout << "A secret 3-digit code locks the vault (all 3 digits are different).\n";
    cout << "After each guess you learn:\n";
    cout << "  CORRECT PLACE = right digit, right position\n";
    cout << "  WRONG PLACE   = right digit, wrong position\n\n";
    shadowSays("1000 combinations. Take your time. Oh wait, you only have 6 tries.");

    int secret[3];
    secret[0] = rand() % 10;

    secret[1] = rand() % 10;
    while (secret[1] == secret[0]) {
        secret[1] = rand() % 10;
    }

    secret[2] = rand() % 10;
    while (secret[2] == secret[0] || secret[2] == secret[1]) {
        secret[2] = rand() % 10;
    }

    bool cracked = false;
    int  attempt = 1;

    while (attempt <= 6 && cracked == false) {
        string g = ask("Attempt " + to_string(attempt) + "/6 - enter 3 different digits: ");

        bool valid = true;
        if (g.length() != 3) valid = false;

        for (int i = 0; i < (int)g.length(); i++) {
            if (!isdigit(g[i])) valid = false;
        }

        if (valid == true) {
            if (g[0] == g[1] || g[0] == g[2] || g[1] == g[2]) valid = false;
        }

        if (valid == false) {
            cout << "Invalid: type exactly 3 DIFFERENT digits (example: 042).\n";
        } else {
            int place     = 0;
            int misplaced = 0;

            for (int i = 0; i < 3; i++) {
                int d = g[i] - '0';
                if (d == secret[i]) {
                    place = place + 1;
                } else {
                    for (int j = 0; j < 3; j++) {
                        if (d == secret[j]) misplaced = misplaced + 1;
                    }
                }
            }

            cout << "  CORRECT PLACE: " << place << "   WRONG PLACE: " << misplaced << "\n";

            if (place == 3) cracked = true;
            else            attempt = attempt + 1;
        }
    }

    if (cracked) {
        int bonus = 100 + (6 - attempt) * 20;
        score = score + bonus;
        cout << "  [+" << bonus << "] VAULT OPEN!\n";
    } else {
        loseLife();
        cout << "The code was " << secret[0] << secret[1] << secret[2] << ".\n";
        if (lives <= 0) return;
    }
    cout << "Lesson: attackers do not guess randomly. They use feedback to narrow the options.\n";
    revealFragment('G');
}

// LEVEL 4 - LOG FORENSICS
void level4Logs() {
    showStatus();
    cout << "=== LEVEL 4 - THE LOG TRAIL ===\n";
    cout << "Someone is hammering the login server. Find the attacker's IP address.\n\n";
    shadowSays("I left no trace. Look all you like.");

    string stamp[8]  = {"02:01:10", "02:03:44", "02:03:51", "02:05:02",
                        "02:06:15", "02:07:33", "02:07:39", "02:09:20"};
    string ip[8]     = {"192.168.1.10", "10.0.0.45", "10.0.0.45", "192.168.1.88",
                        "10.0.0.45", "172.16.0.5", "10.0.0.45", "192.168.1.10"};
    string status[8] = {"SUCCESS", "FAILED", "FAILED", "SUCCESS",
                        "FAILED", "FAILED", "FAILED", "SUCCESS"};

    string uniqueIp[4] = {"192.168.1.10", "10.0.0.45", "192.168.1.88", "172.16.0.5"};

    cout << "TIME      IP ADDRESS      RESULT\n";
    cout << "--------------------------------\n";
    for (int i = 0; i < 8; i++) {
        cout << stamp[i] << "  " << ip[i] << "   " << status[i] << "\n";
    }
    cout << "\nType the attacker's IP, or type SCAN to run the analyzer (-50 pts).\n\n";

    bool scanned = false;
    bool solved  = false;

    while (solved == false) {
        string a = ask("Suspect IP > ");

        if (toUpper(a) == "SCAN") {
            if (scanned == false) {
                score = score - 50;
                scanned = true;
            }
            cout << "\n--- ANALYZER OUTPUT ---\n";
            for (int u = 0; u < 4; u++) {
                int fails = 0;
                for (int j = 0; j < 8; j++) {
                    if (ip[j] == uniqueIp[u] && status[j] == "FAILED") {
                        fails = fails + 1;
                    }
                }
                cout << uniqueIp[u] << " -> " << fails << " failed logins\n";
            }
            cout << "\n";
        } else if (a == "10.0.0.45") {
            solved = true;
        } else {
            cout << "  That IP is not the attacker.\n";
            loseLife();
            if (lives <= 0) return;
        }
    }

    score = score + 200;
    cout << "  [+200] Attacker found! 10.0.0.45 failed 4 times in a few minutes.\n";
    cout << "Lesson: many failed logins from one IP in a short time = brute-force attack.\n";
    revealFragment('I');
}

// LEVEL 5 - STRONGEST PASSWORD
void level5Passwords() {
    showStatus();
    cout << "=== LEVEL 5 - THE LAST DEFENCE ===\n";
    cout << "Only one admin account is still safe. Pick the STRONGEST password.\n\n";
    shadowSays("My dictionary file already knows three of these.");

    cout << "  [A] password123\n";
    cout << "  [B] Saad@2005\n";
    cout << "  [C] Xk9#mQ2$vL7!pR\n";
    cout << "  [D] qwertyuiop\n\n";

    bool solved = false;
    while (solved == false) {
        string a = toUpper(ask("Your choice (A-D): "));

        if (a == "C") {
            solved = true;
        } else if (a == "A" || a == "D") {
            cout << "  Common password! It is in every attacker's wordlist.\n";
            loseLife();
            if (lives <= 0) return;
        } else if (a == "B") {
            cout << "  Looks complex, but it is a name plus a year: easy to guess.\n";
            loseLife();
            if (lives <= 0) return;
        } else {
            cout << "Please choose A, B, C or D.\n";
        }
    }

    score = score + 100;
    cout << "  [+100] Correct! Long, random, mixed characters win.\n";
    cout << "Lesson: length and randomness beat personal info and common words.\n";
    revealFragment('S');
}

// FINAL BOSS - THE KILL SWITCH
bool finalBoss() {
    showStatus();
    cout << "=== FINAL STAGE - THE KILL SWITCH ===\n";
    cout << "The countdown is at 00:00:10. Enter the passphrase.\n\n";
    shadowSays("Impossible... how did you get this far?");
    cout << "Your fragments: " << fragments << "\n\n";

    while (lives > 0) {
        string a = toUpper(ask("ENTER PASSPHRASE > "));

        if (a == "AEGIS") {
            score = score + 200;
            cout << "  [+200] KILL SWITCH ACTIVATED!\n";
            return true;
        }
        cout << "  ACCESS DENIED.\n";
        cout << "Hint: read the fragments in the order you collected them.\n";
        loseLife();
    }
    return false;
}

string getRank() {
    if (score >= 1000) return "ELITE CYBER DEFENDER";
    if (score >= 700)  return "SENIOR ANALYST";
    return "JUNIOR ANALYST";
}

void saveScore() {
    ofstream file(SCORE_FILE.c_str(), ios::app);
    if (file.is_open()) {
        file << playerName << " | " << score << " | " << getRank() << "\n";
    }
}

void showLeaderboard() {
    ifstream file(SCORE_FILE.c_str());
    if (!file.is_open()) return;

    cout << "\n--- SCOREBOARD (name | score | rank) ---\n";
    string line;
    while (getline(file, line)) {
        cout << line << "\n";
    }
}

int main() {
    srand(time(0));

    playerName = ask("Enter your agent name: ");
    if (playerName == "") playerName = "Agent";

    cout << "\n02:13 AM. Air University Security Operations Center.\n";
    cout << "Every screen flashes red.\n\n";
    shadowSays("Hello, " + playerName + ". We are inside your network.");
    shadowSays("In one hour the campus goes dark. Stop us if you can.");
    cout << "\nThe kill-switch passphrase is split into FIVE fragments.\n";
    cout << "You have 3 lives. Every wrong move costs one.\n";
    ask("\nPress Enter to begin...");

    level1Phishing();
    if (lives > 0) level2Cipher();
    if (lives > 0) level3Vault();
    if (lives > 0) level4Logs();
    if (lives > 0) level5Passwords();

    bool won = false;
    if (lives > 0) won = finalBoss();

    if (won) {
        cout << "\n========================================\n";
        cout << "        MISSION COMPLETE: YOU WIN\n";
        cout << "========================================\n";
        shadowSays("...Connection lost. Well played, " + playerName + ".");
        cout << "Lives left  : " << lives << "\n";
    } else {
        cout << "\n========================================\n";
        cout << "     SYSTEM COMPROMISED: GAME OVER\n";
        cout << "========================================\n";
        shadowSays("The lights go out, " + playerName + ". Better luck next time.");
    }
    cout << "Final score : " << score << "\n";
    cout << "Rank earned : " << getRank() << "\n";

    saveScore();
    showLeaderboard();
    return 0;
}
