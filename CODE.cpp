//SAFA_SABIR
#include <iostream>
#include <string>
using namespace std;

// Player class
class Player {
private:
    int playerID;
    string name;
    int age;
    string role;
    int matches;
    int runs;
    int wickets;

public:
    // Constructor for player class
    Player() {
        playerID = 0;
        age = 0;
        matches = 0;
        runs = 0;
        wickets = 0;
    }

    // Function to add a new player
    void addPlayer() {
        cout << "Enter Player ID: ";
        cin >> playerID;
        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, name);
        cout << "Enter Age: ";
        cin >> age;
        cin.ignore();
        cout << "Enter Role (e.g., Batsman, Bowler): ";
        getline(cin, role);
        cout << "Enter Matches Played: ";
        cin >> matches;
        cout << "Enter Runs: ";
        cin >> runs;
        cout << "Enter Wickets: ";
        cin >> wickets;
    }

    // Function to display player details
    void displayPlayer() {
        cout << "Player ID: " << playerID << endl;
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Role: " << role << endl;
        cout << "Matches: " << matches << endl;
        cout << "Runs: " << runs << endl;
        cout << "Wickets: " << wickets << endl;
    }

    // Function to update stats
    void updateStats() {
        cout << "Enter new Runs: ";
        cin >> runs;
        cout << "Enter new Wickets: ";
        cin >> wickets;
        cout << "Enter new Matches: ";
        cin >> matches;
    }

    // Getter for ID
    int getID() { 
        return playerID;
    }
};

// Team class
class Team {
private:
    int teamID;
    string teamName;
    string country;
    Player listOfPlayers[50];  
    int playerCount;  

public:
    // Constructor for team class
    Team() {
        teamID = 0;
        playerCount = 0;
    }

    // Function to add a new team
    void addTeam() {
        cout << "Enter Team ID: ";
        cin >> teamID;
        cin.ignore();
        cout << "Enter Team Name: ";
        getline(cin, teamName);
        cout << "Enter Country: ";
        getline(cin, country);
    }

    // Function to add player to team
    void addPlayerToTeam(Player p) {
        if (playerCount < 50) {
            listOfPlayers[playerCount] = p;
            playerCount++;
        } else {
            cout << "Team is full!" << endl;
        }
    }

    // Function to display team
    void displayTeam() {
        cout << "Team ID: " << teamID << endl;
        cout << "Team Name: " << teamName << endl;
        cout << "Country: " << country << endl;
        cout << "Players:" << endl;
        for (int i = 0; i < playerCount; i++) {
            listOfPlayers[i].displayPlayer();
            cout << "---" << endl;
        }
    }

    // Getter for ID
    int getID() { 
        return teamID; 
    }
};

// CricketBoard class
class CricketBoard {
private:
    int boardID;
    string boardName;
    string country;
    Team listOfTeams[10];  
    int teamCount;  

public:
    // Constructor of CricketBoard class
    CricketBoard() {
        boardID = 0;
        teamCount = 0;
    }

    // Function to add a new board
    void addBoard() {
        cout << "Enter Board ID: ";
        cin >> boardID;
        cin.ignore();
        cout << "Enter Board Name: ";
        getline(cin, boardName);
        cout << "Enter Country: ";
        getline(cin, country);
    }

    // Function to add team to board
    void addTeamToBoard(Team t) {
        if (teamCount < 10) {
            listOfTeams[teamCount] = t;
            teamCount++;
        } else {
            cout << "Board is full!" << endl;
        }
    }

    
    void displayBoard() {
        cout << "Board ID: " << boardID << endl;
        cout << "Board Name: " << boardName << endl;
        cout << "Country: " << country << endl;
        cout << "Teams:" << endl;
        for (int i = 0; i < teamCount; i++) {
            listOfTeams[i].displayTeam();
            cout << "===" << endl;
        }
    }

    
    int getID() { 
        return boardID; 
    }
};

int main() {
    Player allPlayers[100];
    int playerCount = 0;
    Team allTeams[100];
    int teamCount = 0;
    CricketBoard allBoards[100];
    int boardCount = 0;

    int choice;
    do {
        cout << "\nICC Management System Menu:" << endl;
        cout << "1. Add Player" << endl;
        cout << "2. Display All Players" << endl;
        cout << "3. Update Player Stats" << endl;
        cout << "4. Add Team" << endl;
        cout << "5. Add Player to Team" << endl;
        cout << "6. Display All Teams" << endl;
        cout << "7. Add Cricket Board" << endl;
        cout << "8. Add Team to Board" << endl;
        cout << "9. Display All Boards" << endl;
        cout << "10. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                if (playerCount < 100) {
                    Player p;
                    p.addPlayer();
                    allPlayers[playerCount] = p;
                    playerCount++;
                } else {
                    cout << "Player list is full!" << endl;
                }
                break;
            }
            case 2: {
                for (int i = 0; i < playerCount; i++) {
                    allPlayers[i].displayPlayer();
                    cout << "---" << endl;
                }
                break;
            }
            case 3: {
                int id;
                cout << "Enter Player ID to update: ";
                cin >> id;
                for (int i = 0; i < playerCount; i++) {
                    if (allPlayers[i].getID() == id) {
                        allPlayers[i].updateStats();
                        break;
                    }
                }
                break;
            }
            case 4: {
                if (teamCount < 100) {
                    Team t;
                    t.addTeam();
                    allTeams[teamCount] = t;
                    teamCount++;
                } else {
                    cout << "Team list is full!" << endl;
                }
                break;
            }
            case 5: {
                int pid, tid;
                cout << "Enter Player ID: ";
                cin >> pid;
                cout << "Enter Team ID: ";
                cin >> tid;
                Player* p = nullptr;
                for (int i = 0; i < playerCount; i++) {
                    if (allPlayers[i].getID() == pid) {
                        p = &allPlayers[i];
                        break;
                    }
                }
                for (int i = 0; i < teamCount; i++) {
                    if (allTeams[i].getID() == tid && p) {
                        allTeams[i].addPlayerToTeam(*p);
                        break;
                    }
                }
                break;
            }
            case 6: {
                for (int i = 0; i < teamCount; i++) {
                    allTeams[i].displayTeam();
                    cout << "===" << endl;
                }
                break;
            }
            case 7: {
                if (boardCount < 100) {
                    CricketBoard b;
                    b.addBoard();
                    allBoards[boardCount] = b;
                    boardCount++;
                } else {
                    cout << "Board list is full!" << endl;
                }
                break;
            }
            case 8: {
                int tid, bid;
                cout << "Enter Team ID: ";
                cin >> tid;
                cout << "Enter Board ID: ";
                cin >> bid;
                Team* t = nullptr;
                for (int i = 0; i < teamCount; i++) {
                    if (allTeams[i].getID() == tid) {
                        t = &allTeams[i];
                        break;
                    }
                }
                for (int i = 0; i < boardCount; i++) {
                    if (allBoards[i].getID() == bid && t) {
                        allBoards[i].addTeamToBoard(*t);
                        break;
                    }
                }
                break;
            }
            case 9: {
                for (int i = 0; i < boardCount; i++) {
                    allBoards[i].displayBoard();
                    cout << "===" << endl;
                }
                break;
            }
            case 10: {
                cout << "Exiting..." << endl;
                break;
            }
            default:
                cout << "Invalid choice!" << endl;
        }
    } while (choice != 10);

    return 0;
}
