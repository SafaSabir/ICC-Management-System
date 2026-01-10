#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <limits>

using namespace std;

template <class T>
class List {
public:
    vector<T> items;
    void addItem(T item) {
        items.push_back(item);
    }
    void displayAll() {
        for (int i = 0; i < items.size(); i++) {
            items[i].displayInfo();
        }
    }
};

class Person {
public:
    string name;
    int age;
    virtual void displayInfo() = 0;
};

class Player : public Person {
public:
    int playerID;
    string role;
    int matches;
    int runs;
    int wickets;

    Player() {}
    Player(int id, string n, int a, string r, int m, int rn, int w) {
        playerID = id;
        name = n;
        age = a;
        role = r;
        matches = m;
        runs = rn;
        wickets = w;
    }

    void displayInfo() {
        cout << playerID << " | " << name << " | " << role << " | Runs: " << runs << " | Wickets: " << wickets << endl;
    }

    void saveToCSV() {
        ofstream file("players.csv", ios::app);
        if(file.is_open()) {
            file << playerID << "," << name << "," << age << "," << role << "," << matches << "," << runs << "," << wickets << endl;
            file.close();
        }
    }
};

class Team {
public:
    int teamID;
    string teamName;
    string country;
    vector<Player> listOfPlayers;

    void addPlayerToTeam(Player p) {
        listOfPlayers.push_back(p);
    }

    void displayTeam() {
        cout << "Team: " << teamName << " (" << country << ")" << endl;
    }
};

class Match {
public:
    int matchID;
    string team1;
    string team2;
    string venue;
    string result;

    virtual void playMatch() = 0;
    
    void displayMatch() {
        cout << "Match ID: " << matchID << " | " << team1 << " vs " << team2 << " | Result: " << result << endl;
    }
};

class T20Match : public Match {
public:
    int oversLimit = 20;
    void playMatch() {
        result = team1 + " won (T20 Format)";
    }
};

class ODIMatch : public Match {
public:
    int oversLimit = 50;
    void playMatch() {
        result = team2 + " won (ODI Format)";
    }
};

class CricketBoard {
public:
    int boardID;
    string boardName;
    string country;
    vector<Team> listOfTeams;
};

class ICC {
public:
    vector<CricketBoard> boards;
    
    void displayGlobalRankings() {
        cout << "Global Rankings: Updated based on match results." << endl;
    }
};

int main() {
    int choice;
    ICC iccSystem;

    while (true) {
        cout << "\n--- ICC Management System Menu ---" << endl;
        cout << "1. Add New Player\n2. Create New Team\n3. Play T20 Match\n4. Play ODI Match\n5. Exit" << endl;
        cout << "Enter choice: ";
        
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 1) {
            int id, age, m, r, w;
            string name, role;
            
            cout << "Enter ID: "; cin >> id;
            
            // Buffer saaf karna zaroori hai getline se pehle
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
            
            cout << "Enter Name: "; 
            getline(cin, name); // Ab space wala naam masla nahi karega
            
            cout << "Enter Age: "; cin >> age;
            
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter Role: "; 
            getline(cin, role);
            
            cout << "Matches, Runs, Wickets (Space separated): "; 
            cin >> m >> r >> w;
            
            Player p(id, name, age, role, m, r, w);
            p.saveToCSV();
            cout << "Saved successfully to players.csv!" << endl;
        } 
        else if (choice == 2) {
            Team t;
            cout << "Enter Team ID: "; cin >> t.teamID;
            cin.ignore();
            cout << "Enter Team Name: "; getline(cin, t.teamName);
            cout << "Enter Country: "; getline(cin, t.country);
            cout << "Done!" << endl;
        }
        else if (choice == 3) {
            T20Match m;
            cout << "Enter Match ID: "; cin >> m.matchID;
            cin.ignore();
            cout << "Team 1: "; getline(cin, m.team1);
            cout << "Team 2: "; getline(cin, m.team2);
            m.playMatch();
            m.displayMatch();
        }
        else if (choice == 4) {
            ODIMatch m;
            cout << "Enter Match ID: "; cin >> m.matchID;
            cin.ignore();
            cout << "Team 1: "; getline(cin, m.team1);
            cout << "Team 2: "; getline(cin, m.team2);
            m.playMatch();
            m.displayMatch();
        }
        else if (choice == 5) {
            break;
        }
    }
    return 0;
}