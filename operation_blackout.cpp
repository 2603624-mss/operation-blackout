// ===========================================================================
//  OPERATION BLACKOUT  - 
//  A text game in C++: 5 security levels, 3 lives, one final passphrase.
//
//  HOW TO COMPILE AND RUN
//      g++ operation_blackout.cpp -o blackout
//      ./blackout              (on Windows:  blackout.exe)
//
//  HOW TO READ THIS FILE (top to bottom, like a book)
//      PART 1  Libraries          - tools we borrow
//      PART 2  Game memory        - variables that remember the game
//      PART 3  Helper functions   - small tools used everywhere
//      PART 4  The 5 levels + boss - one function each
//      PART 5  Rank + scoreboard  - saving to a file
//      PART 6  main()             - where the program STARTS
//
//  GOLDEN RULE: a computer runs your code line by line, top to bottom,
//  but it only STARTS at main(). Functions above main() are just
//  "recipes" that wait until somebody calls them.
// ===========================================================================


// ---------------------------------------------------------------------------
// PART 1: LIBRARIES
// A library is a box of ready-made tools. "#include" opens the box.
// ---------------------------------------------------------------------------
#include <iostream>   // cout = print on screen, cin = read from keyboard
#include <string>     // the "string" type = text like "hello"
#include <fstream>    // ofstream / ifstream = write / read a FILE
#include <cstdlib>    // rand() and srand() = random numbers
#include <ctime>      // time() = the clock (we use it to shake up the random numbers)
#include <cctype>     // toupper() and isdigit() = tools for single characters

using namespace std;  // lets us type "cout" instead of "std::cout"


// ---------------------------------------------------------------------------
// PART 2: GAME MEMORY (global variables)
// These live OUTSIDE every function, so EVERY function can read and change
// them. They remember the game from one level to the next.
// ---------------------------------------------------------------------------
int    lives      = 3;        // whole number (int). The player starts with 3 lives.
int    score      = 0;        // points collected so far. Starts at zero.
string fragments  = "";       // the secret letters collected. Starts EMPTY ("").
string playerName = "Agent";  // the player's name. Replaced when they type one.

const string SCORE_FILE = "scoreboard.txt";  // "const" = this can NEVER change.
                                             // It is the file where scores are saved.


// ===========================================================================
// PART 3: HELPER FUNCTIONS
// A function is a named recipe. You write it once, and then "call" it by
// name as many times as you like.
// Because these are written ABOVE the levels, the levels can use them.
// ===========================================================================

// ---- toUpper -------------------------------------------------------------
// JOB: turn "hello" into "HELLO".
// WHY: so the player can type "p" or "P" or "aegis" or "AEGIS" - all count.
//      string s  = the text we are given (a private copy)
//      return s  = the text we hand back
string toUpper(string s) {
    for (int i = 0; i < (int)s.length(); i++) {  // i counts 0,1,2... up to the last letter
        s[i] = toupper(s[i]);                    // s[i] = letter number i. Make it a capital.
    }
    return s;                                    // give back the finished text
}

// ---- ask -----------------------------------------------------------------
// JOB: show a question, wait for the player to type a line, return it.
string ask(string question) {
    string answer;               // an empty box to hold what the player types
    cout << question;            // print the question on screen
    if (!getline(cin, answer)) { // read the WHOLE line the player types (spaces too).
                                 // If reading FAILS (keyboard closed, e.g. Ctrl+D),
                                 // quit politely instead of looping forever.
        cout << "\nInput closed. Goodbye.\n";
        exit(0);                 // exit(0) = stop the whole program right now
    }
    return answer;               // hand the answer back to whoever called ask()
}

// ---- showStatus ----------------------------------------------------------
// JOB: print the top bar, for example
//      [ AGENT: Saad | LIVES: ##- | SCORE: 300 | FRAGMENTS: A E _ _ _ ]
void showStatus() {
    cout << "\n[ AGENT: " << playerName << " | LIVES: ";   // "\n" = start a new line

    for (int i = 0; i < 3; i++) {       // repeat 3 times: i = 0, 1, 2
        if (i < lives) cout << "#";     // we still own this life -> draw #
        else           cout << "-";     // life is gone -> draw -
    }

    cout << " | SCORE: " << score << " | FRAGMENTS: ";

    for (int i = 0; i < 5; i++) {                      // 5 fragment slots
        if (i < (int)fragments.length()) cout << fragments[i] << " ";  // collected letter
        else                             cout << "_ ";                 // empty slot
    }
    cout << "]\n\n";
}

// ---- loseLife ------------------------------------------------------------
// JOB: take away one life. Called after every wrong decision.
void loseLife() {
    lives = lives - 1;                                    // 3 becomes 2, etc.
    cout << "  [-1 LIFE] Lives left: " << lives << "\n";
}

// ---- shadowSays ----------------------------------------------------------
// JOB: the villain's voice. Because ALL his lines go through this one
//      function, changing how he talks later takes ONE edit.
void shadowSays(string message) {
    cout << "SHADOW-7: " << message << "\n";
}

// ---- revealFragment ------------------------------------------------------
// JOB: called when a level is WON. Adds that level's secret letter.
void revealFragment(char letter) {
    fragments = fragments + letter;                       // glue the letter on the end
    cout << "\n>>> FRAGMENT RECOVERED: [ " << letter << " ] <<<\n";
    cout << "Collected so far: " << fragments << "\n";
    ask("\nPress Enter to continue...");                  // pause until Enter is pressed
}


// ===========================================================================
// PART 4: THE LEVELS
// Every level has the same shape:
//    1. show the status bar and the story
//    2. loop: ask the player, check the answer
//    3. right answer -> points.  wrong answer -> loseLife()
//    4. "if (lives <= 0) return;" = no lives left, leave the level at once
//    5. at the end -> revealFragment()
// ===========================================================================


// ---------------------------------------------------------------------------
// LEVEL 1 - PHISHING EMAILS
// Skills used: arrays, for loop, while loop, if / else
// ---------------------------------------------------------------------------
void level1Phishing() {
    showStatus();                                        // draw the top bar
    cout << "=== LEVEL 1 - THE POISONED INBOX ===\n";
    cout << "Three emails hit the SOC inbox. Which ones are traps?\n\n";
    shadowSays("Go on, click something. I dare you.");

    // An ARRAY is a numbered row of boxes. string sender[3] = 3 boxes of text,
    // numbered 0, 1, 2 (computers count from ZERO).
    // Box 0 of every array describes email 1, box 1 describes email 2, ...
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
    string answer[3] = {"P", "S", "P"};   // the correct answers. P = Phishing, S = Safe
    string why[3] = {
        "Phishing! 'paypa1' uses the number 1 instead of the letter l, and fake urgency is a classic trick.",
        "Safe. Known sender domain, no pressure, no suspicious link.",
        "Phishing! CEO fraud: urgency, secrecy and gift cards are the red flags."
    };

    for (int i = 0; i < 3; i++) {                        // once per email: i = 0, 1, 2
        cout << "\n--- EMAIL " << (i + 1) << " ---\n";   // i+1 so humans see 1,2,3
        cout << "From: " << sender[i] << "\n";           // sender[i] = box number i
        cout << body[i] << "\n\n";

        // INPUT VALIDATION: keep asking until the player types exactly P or S.
        string a = toUpper(ask("Is it Phishing (P) or Safe (S)? "));
        while (a != "P" && a != "S") {                   // "!=" means "is NOT equal to"
            a = toUpper(ask("Please type P or S: "));    // && means AND (both must be true)
        }

        if (a == answer[i]) {                            // "==" means "is equal to"
            score = score + 100;
            cout << "  [+100] Correct!\n";
        } else {
            cout << "  Wrong call!\n";
            loseLife();
            if (lives <= 0) return;                      // out of lives: leave this level
        }
        cout << why[i] << "\n";                          // always teach the lesson
    }
    revealFragment('A');                                 // level cleared -> letter A
}


// ---------------------------------------------------------------------------
// LEVEL 2 - CAESAR CIPHER
// A Caesar cipher moves every letter forward by the same number.
// Here the shift is 3:  F->I  I->L  R->U  E->H  W->Z  A->D  L->O  L->O
//                       "FIREWALL" becomes "ILUHZDOO".
// Skills used: while loop, true/false variables (bool), strings
// ---------------------------------------------------------------------------
void level2Cipher() {
    showStatus();
    cout << "=== LEVEL 2 - THE INTERCEPTED MESSAGE ===\n";
    cout << "A word was encrypted with a Caesar cipher (every letter shifted forward).\n\n";
    shadowSays("Nobody can read my messages. Nobody.");

    string cipher = "ILUHZDOO";    // what the player SEES (scrambled)
    string plain  = "FIREWALL";    // the real answer (never shown)

    cout << "Encrypted word: " << cipher << "\n";
    cout << "You have 3 attempts. Type HINT for a clue (-50 points).\n\n";

    // A bool is a switch that is either true or false.
    bool solved   = false;         // flips to true when the player is right
    bool hintUsed = false;         // makes sure the hint only costs points ONCE
    int  attempt  = 1;             // which try we are on

    // Keep looping while: tries remain  AND  the puzzle is not solved yet.
    while (attempt <= 3 && solved == false) {
        // to_string(1) turns the number 1 into the text "1" so we can glue it on.
        string guess = toUpper(ask("Attempt " + to_string(attempt) + "/3 > "));

        if (guess == "HINT") {
            if (hintUsed == false) {      // first time only
                score = score - 50;       // the hint costs 50 points
                hintUsed = true;          // remember we already charged for it
            }
            cout << "Clue: shift every letter 3 places BACK. (D->A, E->B, F->C)\n";
            // NOTE: asking for a hint does NOT use up an attempt.
        } else if (guess == plain) {
            solved = true;                // loop will stop on the next check
        } else {
            cout << "  Gibberish. Wrong decryption.\n";
            attempt = attempt + 1;        // a wrong guess uses one attempt
        }
    }

    if (solved) {
        // Fewer attempts = more points:  1st try 200,  2nd 150,  3rd 100
        int bonus = 200 - (attempt - 1) * 50;
        score = score + bonus;
        cout << "  [+" << bonus << "] Decrypted! The target is the FIREWALL.\n";
    } else {
        loseLife();                       // all 3 attempts failed
        cout << "The answer was " << plain << ".\n";
        if (lives <= 0) return;
    }
    cout << "Lesson: a Caesar cipher has only 25 possible shifts, so it is easy to brute-force.\n";
    revealFragment('E');
}


// ---------------------------------------------------------------------------
// LEVEL 3 - THE VAULT (guess the secret code, like the game Mastermind)
// Skills used: rand(), number arrays, nested loops, validation
// ---------------------------------------------------------------------------
void level3Vault() {
    showStatus();
    cout << "=== LEVEL 3 - THE VAULT ===\n";
    cout << "A secret 3-digit code locks the vault (all 3 digits are different).\n";
    cout << "After each guess you learn:\n";
    cout << "  CORRECT PLACE = right digit, right position\n";
    cout << "  WRONG PLACE   = right digit, wrong position\n\n";
    shadowSays("1000 combinations. Take your time. Oh wait, you only have 6 tries.");

    // ---- Step 1: build the secret code (3 DIFFERENT random digits) ----
    // rand() gives a huge random number. "% 10" keeps only the remainder
    // after dividing by 10, so the result is always 0..9.
    int secret[3];                          // 3 empty number boxes
    secret[0] = rand() % 10;                // first digit: anything

    secret[1] = rand() % 10;
    while (secret[1] == secret[0]) {        // same as the first? pick again
        secret[1] = rand() % 10;
    }

    secret[2] = rand() % 10;
    while (secret[2] == secret[0] || secret[2] == secret[1]) {   // || means OR
        secret[2] = rand() % 10;            // same as one of the others? pick again
    }

    bool cracked = false;
    int  attempt = 1;

    // ---- Step 2: let the player guess, up to 6 times ----
    while (attempt <= 6 && cracked == false) {
        string g = ask("Attempt " + to_string(attempt) + "/6 - enter 3 different digits: ");

        // ---- Step 2a: is the guess in the right SHAPE? ----
        bool valid = true;                                   // assume OK until proven bad
        if (g.length() != 3) valid = false;                  // must be exactly 3 characters

        for (int i = 0; i < (int)g.length(); i++) {
            if (!isdigit(g[i])) valid = false;               // "!" = NOT. Every char must be 0-9
        }

        if (valid == true) {                                 // only safe to look at g[0..2] now
            if (g[0] == g[1] || g[0] == g[2] || g[1] == g[2]) valid = false;   // no repeats
        }

        if (valid == false) {
            cout << "Invalid: type exactly 3 DIFFERENT digits (example: 042).\n";
            // We do NOT add 1 to attempt, so a typo costs nothing.
        } else {
            // ---- Step 2b: compare the guess with the secret ----
            int place     = 0;       // digits in the correct spot
            int misplaced = 0;       // right digit, wrong spot

            for (int i = 0; i < 3; i++) {            // look at each guessed digit
                int d = g[i] - '0';                  // turn the CHARACTER '7' into the NUMBER 7
                if (d == secret[i]) {
                    place = place + 1;               // same digit, same spot
                } else {
                    for (int j = 0; j < 3; j++) {    // is it hiding in another spot?
                        if (d == secret[j]) misplaced = misplaced + 1;
                    }
                }
            }

            cout << "  CORRECT PLACE: " << place << "   WRONG PLACE: " << misplaced << "\n";

            if (place == 3) cracked = true;          // all 3 exact -> vault opens
            else            attempt = attempt + 1;   // otherwise that was one attempt
        }
    }

    if (cracked) {
        int bonus = 100 + (6 - attempt) * 20;        // faster = bigger bonus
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


// ---------------------------------------------------------------------------
// LEVEL 4 - LOG FORENSICS
// Find the IP address with lots of FAILED logins in a short time.
// Skills used: "parallel" arrays, counting, nested loops
// ---------------------------------------------------------------------------
void level4Logs() {
    showStatus();
    cout << "=== LEVEL 4 - THE LOG TRAIL ===\n";
    cout << "Someone is hammering the login server. Find the attacker's IP address.\n\n";
    shadowSays("I left no trace. Look all you like.");

    // PARALLEL ARRAYS: box i of each array belongs to the SAME log line.
    // Example: line 1 is stamp[1]="02:03:44", ip[1]="10.0.0.45", status[1]="FAILED".
    string stamp[8]  = {"02:01:10", "02:03:44", "02:03:51", "02:05:02",
                        "02:06:15", "02:07:33", "02:07:39", "02:09:20"};
    string ip[8]     = {"192.168.1.10", "10.0.0.45", "10.0.0.45", "192.168.1.88",
                        "10.0.0.45", "172.16.0.5", "10.0.0.45", "192.168.1.10"};
    string status[8] = {"SUCCESS", "FAILED", "FAILED", "SUCCESS",
                        "FAILED", "FAILED", "FAILED", "SUCCESS"};

    // The 4 DIFFERENT addresses that appear above (used by the analyzer).
    string uniqueIp[4] = {"192.168.1.10", "10.0.0.45", "192.168.1.88", "172.16.0.5"};

    cout << "TIME      IP ADDRESS      RESULT\n";
    cout << "--------------------------------\n";
    for (int i = 0; i < 8; i++) {                         // print all 8 log lines
        cout << stamp[i] << "  " << ip[i] << "   " << status[i] << "\n";
    }
    cout << "\nType the attacker's IP, or type SCAN to run the analyzer (-50 pts).\n\n";

    bool scanned = false;        // the analyzer only costs points ONCE
    bool solved  = false;

    while (solved == false) {
        string a = ask("Suspect IP > ");

        if (toUpper(a) == "SCAN") {
            if (scanned == false) {
                score = score - 50;
                scanned = true;
            }
            cout << "\n--- ANALYZER OUTPUT ---\n";
            for (int u = 0; u < 4; u++) {                 // for each different IP...
                int fails = 0;                            // ...start counting at zero
                for (int j = 0; j < 8; j++) {             // ...walk through ALL log lines
                    if (ip[j] == uniqueIp[u] && status[j] == "FAILED") {
                        fails = fails + 1;                // same IP AND failed -> count it
                    }
                }
                cout << uniqueIp[u] << " -> " << fails << " failed logins\n";
            }
            cout << "\n";
        } else if (a == "10.0.0.45") {                    // the real attacker
            solved = true;
        } else {                                          // any other text = wrong suspect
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


// ---------------------------------------------------------------------------
// LEVEL 5 - STRONGEST PASSWORD
// Skills used: if / else if chain, while loop
// ---------------------------------------------------------------------------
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

        // An if / else-if chain checks the conditions from top to bottom
        // and runs ONLY the first one that is true.
        if (a == "C") {
            solved = true;                                // the right one
        } else if (a == "A" || a == "D") {
            cout << "  Common password! It is in every attacker's wordlist.\n";
            loseLife();
            if (lives <= 0) return;
        } else if (a == "B") {
            cout << "  Looks complex, but it is a name plus a year: easy to guess.\n";
            loseLife();
            if (lives <= 0) return;
        } else {
            cout << "Please choose A, B, C or D.\n";      // typo: no life lost
        }
    }

    score = score + 100;
    cout << "  [+100] Correct! Long, random, mixed characters win.\n";
    cout << "Lesson: length and randomness beat personal info and common words.\n";
    revealFragment('S');
}


// ---------------------------------------------------------------------------
// FINAL BOSS - THE KILL SWITCH
// The fragments were A, E, G, I, S (in order) = "AEGIS".
// This function ANSWERS a yes/no question: "did the player win?"
//    bool = the function returns true (won) or false (lost).
// ---------------------------------------------------------------------------
bool finalBoss() {
    showStatus();
    cout << "=== FINAL STAGE - THE KILL SWITCH ===\n";
    cout << "The countdown is at 00:00:10. Enter the passphrase.\n\n";
    shadowSays("Impossible... how did you get this far?");
    cout << "Your fragments: " << fragments << "\n\n";

    while (lives > 0) {                                   // keep going while lives remain
        string a = toUpper(ask("ENTER PASSPHRASE > "));

        if (a == "AEGIS") {
            score = score + 200;
            cout << "  [+200] KILL SWITCH ACTIVATED!\n";
            return true;                                  // WIN: leave and report "true"
        }
        cout << "  ACCESS DENIED.\n";
        cout << "Hint: read the fragments in the order you collected them.\n";
        loseLife();
    }
    return false;                                         // lives ran out: LOSS
}


// ===========================================================================
// PART 5: RANK + SCOREBOARD (working with a FILE)
// ===========================================================================

// ---- getRank -------------------------------------------------------------
// JOB: choose a title from the final score.
// "return" ends the function immediately, so the order below matters:
// the biggest score is checked first.
string getRank() {
    if (score >= 1000) return "ELITE CYBER DEFENDER";
    if (score >= 700)  return "SENIOR ANALYST";
    return "JUNIOR ANALYST";                              // everything else
}

// ---- saveScore -----------------------------------------------------------
// JOB: add ONE line to scoreboard.txt  ->  "Saad | 1100 | ELITE CYBER DEFENDER"
// ofstream = "output file stream" = a pipe that writes into a file.
// ios::app = APPEND: add to the end, never erase what is already there.
void saveScore() {
    ofstream file(SCORE_FILE.c_str(), ios::app);          // open the file (creates it if missing)
    if (file.is_open()) {                                 // only write if opening worked
        file << playerName << " | " << score << " | " << getRank() << "\n";
    }
}                                                         // file closes by itself here

// ---- showLeaderboard -----------------------------------------------------
// JOB: read scoreboard.txt back and print every saved line.
// ifstream = "input file stream" = a pipe that reads from a file.
void showLeaderboard() {
    ifstream file(SCORE_FILE.c_str());                    // open for READING
    if (!file.is_open()) return;                          // no file yet: nothing to show

    cout << "\n--- SCOREBOARD (name | score | rank) ---\n";
    string line;
    while (getline(file, line)) {                         // read one line at a time...
        cout << line << "\n";                             // ...and print it, until the file ends
    }
}


// ===========================================================================
// PART 6: main()  -  WHERE THE PROGRAM STARTS
// The computer ALWAYS begins here. main() is like a film director:
// it does no acting itself, it just calls everyone in the right order.
// ===========================================================================
int main() {
    // srand "seeds" the random generator with the current clock time.
    // Without it, rand() gives the SAME "random" numbers every run.
    srand(time(0));

    playerName = ask("Enter your agent name: ");
    if (playerName == "") playerName = "Agent";           // nothing typed -> default name

    // ---- story intro ----
    cout << "\n02:13 AM. Air University Security Operations Center.\n";
    cout << "Every screen flashes red.\n\n";
    shadowSays("Hello, " + playerName + ". We are inside your network.");
    shadowSays("In one hour the campus goes dark. Stop us if you can.");
    cout << "\nThe kill-switch passphrase is split into FIVE fragments.\n";
    cout << "You have 3 lives. Every wrong move costs one.\n";
    ask("\nPress Enter to begin...");

    // ---- play the levels ----
    // Level 1 always runs. Each next level runs ONLY IF the player is alive.
    level1Phishing();
    if (lives > 0) level2Cipher();
    if (lives > 0) level3Vault();
    if (lives > 0) level4Logs();
    if (lives > 0) level5Passwords();

    bool won = false;                                     // assume the player lost
    if (lives > 0) won = finalBoss();                     // boss fight only if still alive

    // ---- ending ----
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

    saveScore();            // add this game to scoreboard.txt
    showLeaderboard();      // print every saved game
    return 0;               // 0 = "the program finished normally"
}
