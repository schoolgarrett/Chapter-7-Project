#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

// Function Prototypes as specified in the project requirements
void getTeams(string filename, vector<string>& teamVector);
int findWinner(string teamName, const vector<string>& winnersVector);

int main() {
    vector<string> teams;
    vector<string> winners;
    string userTeam;

    // 1. Load data into vectors using the required getTeams function
    getTeams("Teams.txt", teams);
    getTeams("WorldSeriesWinners.txt", winners);

    // 2. Display the list of unique team names that have won at least once
    cout << "Team Names:" << endl;
    for (const string& team : teams) {
        cout << team << endl;
    }
    cout << endl;

    // 3. Start the sentinel-controlled loop
    cout << "Enter the name of a team (enter quit to end): " << endl;
    getline(cin, userTeam);

    while (userTeam != "quit") {
        // 4. Determine and display the number of wins
        int winCount = findWinner(userTeam, winners);

        cout << userTeam << " won the World Series " << winCount << " times." << endl;

        // 5. Prompt for next team or sentinel value to terminate
        cout << "Enter the name of a team (enter quit to end): " << endl;
        getline(cin, userTeam);
    }

    return 0;
}

/**
 * Reads data from a file and adds it to the end of a vector.
 * Includes required file validation and termination on error.
 */
void getTeams(string filename, vector<string>& teamVector) {
    ifstream inputFile(filename);

    // Requirement: Verify file is opened correctly; otherwise, terminate
    if (!inputFile) {
        cout << "Error: Could not open file " << filename << ". Terminating program." << endl;
        exit(EXIT_FAILURE);
    }

    string entry;
    while (getline(inputFile, entry)) {
        if (!entry.empty()) {
            teamVector.push_back(entry);
        }
    }

    inputFile.close();
}

/**
 * Searches the winners vector for the specified team.
 * Uses a range-based for loop as required by the instructions.
 */
int findWinner(string teamName, const vector<string>& winnersVector) {
    int count = 0;

    // Requirement: Use a range-based for loop to iterate
    for (const string& winner : winnersVector) {
        if (winner == teamName) {
            count++;
        }
    }

    return count;
}