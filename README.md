# Operation Blackout: An Interactive Cyber Security Mission Game

A story-driven, text-based cyber security game written in C++. You play a security analyst at a university Security Operations Center, racing to stop a fictional hacker group, **SHADOW-7**, before the campus network goes dark.

**Course:** Introduction to Cyber Security (Semester 1 End Project)
**University:** Air University, Islamabad
**Section:** BSCYS-I-C
**Submitted to:** Ma'am Laraib Javed

**Live demo:** https://cyber-security-game.netlify.app/

## Team

| Name | Roll No. |
|---|---|
| Muhammad Saad Safiullah | 2603624 |
| Reshail Azad | 2603549 |
| Muhammad Usman | 2603573 |
| Muhammad Dawood Raja | 2603663 |

## Storyline

It is 2:13 AM when SHADOW-7 announces that the campus network will go dark in one hour. A kill-switch can stop the attack, but its passphrase is split into five fragments hidden behind five security challenges. You start with **three lives**, and every wrong decision costs one. Lose them all and the game is over.

## Levels

| Level | Challenge | Concept taught | Max points |
|---|---|---|---|
| 1. The Poisoned Inbox | Classify three emails as phishing or safe | Phishing, fake domains, urgency tricks, CEO fraud | 300 |
| 2. The Intercepted Message | Decrypt a Caesar-cipher word in three attempts | Basic encryption and why simple ciphers are weak | 200 |
| 3. The Vault | Crack a random 3-digit code in six tries using feedback | How attackers narrow down guesses (brute force) | 200 |
| 4. The Log Trail | Identify the attacker from a server log | Detecting repeated failed logins | 200 |
| 5. The Last Defence | Choose the strongest of four passwords | Password strength, length and randomness | 100 |
| Final Stage | Combine the five fragments into the passphrase | Putting all knowledge together | 200 |

**Total:** 1,200 points. Using a hint or the log analyzer reduces the score for that level.

### Ranks

| Score | Rank |
|---|---|
| 1,000 and above | Elite Cyber Defender |
| 700 to 999 | Senior Analyst |
| Below 700 | Junior Analyst |

## Features

- Story-based gameplay with a recurring antagonist who reacts between levels
- Typewriter-style text animation, with an option to skip it
- Status bar showing lives, score and collected fragments at every level
- Hints and an analyzer tool that cost points
- Randomly generated vault code, so every game is different
- Complete input validation on every question
- Scoreboard saved to a text file that keeps results between sessions

## Programming Concepts Used

Functions, selection (`if/else`, `switch`), loops (`for`, `while`, `do-while`), arrays, strings, random numbers (`rand`, `srand`), file handling (`ofstream`, `ifstream`), global state and constants, and input validation.

## Technical Details

- **Language:** C++ (C++11)
- **Libraries:** `iostream`, `string`, `fstream`, `cctype`, `cstdlib`, `ctime`, `thread`, `chrono`
- **Platform:** Windows, Linux and macOS terminals
- **Output file:** `scoreboard.txt`, created automatically
- **Structure:** one source file with `main()`, helper functions, five level functions, a final-stage function, ending functions and scoreboard functions

## How to Run

```bash
g++ -std=c++11 main.cpp -o blackout
./blackout
```

On Windows, run `blackout.exe` instead of `./blackout`. Replace `main.cpp` with the actual name of the source file.

## Scope

Every challenge is a harmless simulation with fixed or randomly generated data inside the program. The project includes no real hacking tools, no network access and no real attack capability.

## Documents

- Project report (PDF)
- Presentation deck (PPTX)
