#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

void getTeams(const string& filename, vector<string>& list);
int findWinner(const string& team, const vector<string>& winners);
void displayTeams(const vector<string>& teams);

int main() {
    vector<string> teams;
    vector<string> winners;

    getTeams("Teams.txt", teams);
    getTeams("WorldSeriesWinners.txt", winners);

    displayTeams(teams);

    cout << "\nEnter a team name exactly as shown (type quit to stop).\n";

    string teamName;
    while (true) {
        cout << "\nTeam: ";
        getline(cin, teamName);

        if (teamName == "quit") break;

        int count = findWinner(teamName, winners);
        cout << teamName << " won the World Series " << count
            << " time(s) from 1903 to 2012." << endl;
    }

    cout << "\nDone.\n";
    return 0;
}

/*
Function: getTeams
Purpose : Reads each line from filename and pushes into vector.
*/
void getTeams(const string& filename, vector<string>& list) {
    ifstream fin(filename);
    if (!fin) {
        cout << "Error: Could not open file: " << filename << endl;
        exit(1);
    }

    string line;
    while (getline(fin, line)) {
        if (!line.empty()) list.push_back(line);
    }

    fin.close();
}

/*
Function: findWinner
Purpose : Counts occurrences of team in winners vector (range-based for loop).
*/
int findWinner(const string& team, const vector<string>& winners) {
    int count = 0;
    for (const string& w : winners) {
        if (w == team) count++;
    }
    return count;
}

/*
Function: displayTeams
Purpose : Prints the team list to screen.
*/
void displayTeams(const vector<string>& teams) {
    cout << "World Series Teams List\n";
    cout << "----------------------\n";
    for (const string& t : teams) {
        cout << t << endl;
    }
}
