#include <iostream>
#include <fstream>
#include <cstring>
#include <ctime>
#include <iomanip>
#include <limits>

using namespace std;

const unsigned short MAX_TEAMS=16;
const unsigned short MAX_PLAYERS=26;
const unsigned short MAX_TEAM_NAME_SIZE=51;
const unsigned short MAX_CITY_NAME_SIZE=51;
const unsigned short MAX_FILE_NAME_SIZE=101;
const unsigned short MAX_MAIN_MENU_OPTIONS=11;
const unsigned short MAX_SUBMENU_OPTIONS=2;

enum MENU_OPTIONS {
    MENU_ADD_TEAMS =1,
    MENU_DISPLAY_TEAMS,
    MENU_MOST_TOURNAMENT_WINS,
    MENU_TEAMS_BELOW_PLAYERS,
    MENU_SORT_TEAMS_REGNUM_ASC,
    MENU_ORGANIZE_CHAMPIONSHIP,
    MENU_CHAMPIONSHIP_RESULTS,
    MENU_SHOW_SUBMENU_OPTIONS,
    MENU_SAVE_TO_BINARY_FILE,
    MENU_LOAD_FROM_BINARY_FILE,
    MENU_TRUNCATE_FILE,
    MENU_EXIT=0
};
enum SUBMENU_OPTIONS {
    SUBMENU_DISPLAY_WINNERS_ATOZ = 1,
   SUBMENU_SEARCH_CITY_YEAR,
   SUBMENU_EXIT = 0
};

struct Team {
    unsigned short regNum;
    char name[MAX_TEAM_NAME_SIZE];
    char city[MAX_CITY_NAME_SIZE];
    unsigned short foundingYear;
    unsigned short playerCount;
    unsigned short tournamentWins;
    unsigned short wins = 0;
    unsigned short losses = 0;
    unsigned short draws = 0;
};
struct Championship {
    Team teams[16]{};
    char fileName[MAX_FILE_NAME_SIZE];
    unsigned short count{};
};


void initChampionship(Championship &champ);

void runSystem(Championship &champ);

void waitForInput();



void displayMenu();

void displaySubMenu();



void handleMenuChoice(Championship &champ,unsigned short choice);

void handleSubMenuChoice(Championship &champ);

void validateUnsignedShort(unsigned short &input, short minVal, short maxVal);

void validateString(char *str, int size);

bool duplicateRegNum(unsigned short regNum, Championship &champ);

void validateRegNum(unsigned short &tempRegNum, Championship &champ);

bool areStringsEqualCaseInsensitive(const char* s1, const char* s2);

unsigned short findMaxNameLength(Team teams[],unsigned short count);

unsigned short findMaxCityLength(Team teams[],unsigned short count);

bool duplicateTeamName(const char *name, Championship &champ);

void validateTeamName(char *teamName, Championship &champ);



void addTeams(Championship &champ);

void printTeams(Team teams[], unsigned short count);

unsigned short mostTournamentWins(Championship &champ);

void showMostTournamentWins(Championship &champ);

void showTeamsBelowPlayers(Championship &champ);

void sortTeamsByRegNumberAsc(Championship &champ);

void displayWinnersAlphabetically(Championship &champ);

void searchByCityAndYear(Championship &champ);


void saveToBinaryFile(Championship &champ);

void loadFromBinaryFile(Championship &champ);


void resetChampionship(Championship &champ);

void organizeChampionship(Championship &champ);

void showChampionShipResults(Championship &champ);

int main() {
    srand(time(0));
    Championship champ;
    initChampionship(champ);

    loadFromBinaryFile(champ);
    runSystem(champ);

    return 0;
}

void displayMenu() {
    cout << "\n+------------------------------------------------+" << endl;
    cout << "|           FOOTBALL CHAMPIONSHIP MENU           |" << endl;
    cout << "+------------------------------------------------+" << endl;
    cout << "| 1.  Add teams                                  |" << endl;
    cout << "| 2.  Display all teams                          |" << endl;
    cout << "| 3.  Find team with most wins                   |" << endl;
    cout << "| 4.  Show teams below 16 players                |" << endl;
    cout << "| 5.  Sort teams (by Reg Number asc)             |" << endl;
    cout << "| 6.  Organize Championship (Simulate)           |" << endl;
    cout << "| 7.  View Championship Results                  |" << endl;
    cout << "| 8.  Show search/filter submenu                 |" << endl;
    cout << "| 9.  Save to file                               |" << endl;
    cout << "| 10. Load from file                             |" << endl;
    cout << "| 11. DELETE CHAMPIONSHIP (Truncate File)        |" << endl;
    cout << "| 0.  Exit                                       |" << endl;
    cout << "+------------------------------------------------+" << endl;
}

void displaySubMenu() {
    cout << "\n+------------------------------------------------+" << endl;
    cout << "|           SEARCH AND FILTER SUBMENU            |" << endl;
    cout << "+------------------------------------------------+" << endl;
    cout << "| 1.  Display winners sorted A-Z                 |" << endl;
    cout << "| 2.  Search by City and Founding Year           |" << endl;
    cout << "| 0.  Back to main menu                          |" << endl;
    cout << "+------------------------------------------------+" << endl;
}

void waitForInput(){
    cout << "\nPress Enter to continue...";

    if (cin.peek() == EOF || cin.peek() == '\n') {
        cin.get();
    } else {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();
    }
}

void runSystem(Championship &champ) {
    unsigned short choice;
    do {
        displayMenu();
        cout << "Enter your choice (0-"<<MAX_MAIN_MENU_OPTIONS<<"):";
        validateUnsignedShort(choice, 0, MAX_MAIN_MENU_OPTIONS);
        handleMenuChoice(champ, choice);
    }while (choice != SUBMENU_EXIT);
}

void handleMenuChoice(Championship &champ,unsigned short choice) {
    switch (choice) {
        case MENU_ADD_TEAMS:
            addTeams(champ);
            waitForInput();
            break;

        case MENU_DISPLAY_TEAMS:
            printTeams(champ.teams,champ.count);
            waitForInput();
            break;

        case MENU_MOST_TOURNAMENT_WINS:
            showMostTournamentWins(champ);
            waitForInput();
            break;

        case MENU_TEAMS_BELOW_PLAYERS:
            showTeamsBelowPlayers(champ);
            waitForInput();
            break;

        case MENU_SORT_TEAMS_REGNUM_ASC:
            sortTeamsByRegNumberAsc(champ);
            waitForInput();
            break;

        case MENU_ORGANIZE_CHAMPIONSHIP:
            organizeChampionship(champ);
            waitForInput();
            break;

        case MENU_CHAMPIONSHIP_RESULTS:
            showChampionShipResults(champ);
            waitForInput();
            break;

        case MENU_SHOW_SUBMENU_OPTIONS:
            handleSubMenuChoice(champ);
            break;

        case MENU_SAVE_TO_BINARY_FILE:
            saveToBinaryFile(champ);
            waitForInput();
            break;
        case MENU_LOAD_FROM_BINARY_FILE:
            loadFromBinaryFile(champ);
            waitForInput();
            break;
        case MENU_TRUNCATE_FILE:
            char confirm;
            cout << "\nWARNING: This will delete all teams and wipe the save file!"<<endl;
            cout << "Are you absolutely sure? (y/n): ";
            cin >> confirm;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (confirm != 'y' && confirm != 'Y') {
                cout<<"Operation cancelled"<< endl;
            } else {
                resetChampionship(champ);
            }
            waitForInput();
            break;
        case MENU_EXIT:
            saveToBinaryFile(champ);
            cout << "Changes saved automatically." << endl;
            waitForInput();
            cout << "Exiting system..." << endl;
            break;
    }
}

void handleSubMenuChoice(Championship &champ) {
    unsigned short choice = 99;
    do {
        displaySubMenu();
        cout << "Choice: ";
        validateUnsignedShort(choice, 0, MAX_SUBMENU_OPTIONS);
        switch (choice) {
            case SUBMENU_DISPLAY_WINNERS_ATOZ:
                displayWinnersAlphabetically(champ);
                waitForInput();
                break;
            case SUBMENU_SEARCH_CITY_YEAR:
                searchByCityAndYear(champ);
                waitForInput();
                break;
            case SUBMENU_EXIT:
                cout << "Exiting submenu...\n";
                break;
        }

    }while (choice !=SUBMENU_EXIT);
}

void validateUnsignedShort(unsigned short &input, const short minVal, const short maxVal) {
    int checker;
    while (true) {
        if (cin >> checker) {
            if (checker >= minVal && checker <= maxVal) {
                input = static_cast<unsigned short>(checker);
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }
        }
        cout << "Invalid input, please enter a positive number between: " << minVal << " and " << maxVal<<endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void validateString(char *str, const int size) {
    while (true) {
        cin.getline(str, size);
        if (cin.fail()) {
            cout << "Error: Input too long. Try again: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        int len = strlen(str);
        bool onlySpaces = true;
        bool allAlphaOrSpace = true;

        for (int i = 0; i < len; i++) {
            if (!isspace(static_cast<unsigned char>(str[i]))) {
                onlySpaces = false;
            }
            if (!isalpha(static_cast<unsigned char>(str[i])) && !isspace(static_cast<unsigned char>(str[i]))) {
                allAlphaOrSpace = false;
                break;
            }
        }

        if (len == 0 || onlySpaces) {
            cout << "Error: Field cannot be empty or only spaces. Try again: "<<endl;
            continue;
        }

        if (!allAlphaOrSpace) {
            cout << "Error: Only letters and spaces allowed. Try again: "<<endl;
            continue;
        }

        break;
    }
}

bool duplicateRegNum(const unsigned short regNum, Championship &champ) {
    for (int i = 0; i < champ.count; i++) {
        if (regNum == champ.teams[i].regNum) return true;
    }
    return false;
}

void validateRegNum(unsigned short &tempRegNum, Championship &champ) {
    while (true) {
        validateUnsignedShort(tempRegNum, 1, MAX_TEAMS);
        if (duplicateRegNum(tempRegNum, champ)) {
            cout << "Error: Registration Number already exists. Try again: ";
        }
        else {
            break;
        }

    }
}

bool areStringsEqualCaseInsensitive(const char* s1, const char* s2) {
    if (strlen(s1) != strlen(s2)) return false;

    for (int i = 0; s1[i] != '\0'; i++) {
        if (tolower(static_cast<unsigned char>(s1[i])) != tolower(static_cast<unsigned char>(s2[i]))) {
            return false;
        }
    }
    return true;
}

unsigned short findMaxNameLength(Team teams[],unsigned short count) {
    unsigned short maxStrLen = strlen(teams[0].name);
    for (int i=0;i<count;i++) {
        if (maxStrLen < strlen(teams[i].name)) {
            maxStrLen = strlen(teams[i].name);
        }
    }
    return maxStrLen;
}

unsigned short findMaxCityLength(Team teams[],unsigned short count) {
    unsigned short maxStrLen = strlen(teams[0].city);
    for (int i=0;i<count;i++) {
        if (maxStrLen < strlen(teams[i].city)) {
            maxStrLen = strlen(teams[i].city);
        }
    }
    return maxStrLen;
}

bool duplicateTeamName(const char *name,Championship &champ) {
    for (int i = 0; i < champ.count; i++) {
        if (areStringsEqualCaseInsensitive(name, champ.teams[i].name)) return true;
    }
    return false;
}

void validateTeamName(char *teamName,Championship &champ) {
    while (true) {
        validateString(teamName, MAX_TEAM_NAME_SIZE);
        if (duplicateTeamName(teamName, champ)) {
            cout << "Error: Name already exists. Try again: ";
        } else break;
    }
}

void initChampionship(Championship &champ) {
 champ.count = 0;
    strcpy(champ.fileName, "championship.dat");
}


void addTeams(Championship &champ) {
    if (champ.count >= MAX_TEAMS) {
        cout << "League is full.\n";
        return;
    }
    unsigned short n;
    cout << "Teams to add (Max " << MAX_TEAMS - champ.count << "): ";
    validateUnsignedShort(n, 0, MAX_TEAMS - champ.count);
    for (int i = 0; i < n; i++) {
        Team team{};
        cout<<"---- Team #"<<champ.count+1 <<"----"<<endl;
        cout << "Reg Number (1-16): ";
        validateRegNum(team.regNum, champ);
        cout << "Name: ";
        validateTeamName(team.name, champ);
        cout << "City: ";
        validateString(team.city, MAX_CITY_NAME_SIZE);
        cout << "Founding Year (1800-2025): ";
        validateUnsignedShort(team.foundingYear, 1800, 2025);
        cout << "Players (1-26; Recommended >=16): ";
        validateUnsignedShort(team.playerCount, 1, MAX_PLAYERS);
        cout << "Previous Titles: ";
        validateUnsignedShort(team.tournamentWins, 0, 500);
        champ.teams[champ.count]= team;
        champ.count++;
        cout <<string(55, '-') << "\n";
    }
}

void printTeams(Team teams[], unsigned short count) {
    if (count ==0) {
        cout<<"No teams to show"<<endl;
        return;
    }

    cout << "\n" << string(95, '-') << "\n";
    cout << "| " << left << setw(2) << "No" << "| " << setw(4) << "REG" << "| " << setw(findMaxNameLength(teams,count)+1) << "NAME"
            << "| " << setw(findMaxCityLength(teams,count)+1) << "CITY" << "| " << setw(6) << "YEAR" << "| " << setw(7) << "PLAYERS" << "| "
            << setw(3) << "WINS |\n";
    cout << string(95, '-') << "\n";
    for (int i = 0; i < count; i++) {
        cout << "| " << left << setw(2) << setfill(' ') << (i + 1) << setfill(' ')
                << "| " << setw(4) << teams[i].regNum << "| " << setw(findMaxNameLength(teams,count)+1) << teams[i].name
                << "| " << setw(findMaxCityLength(teams,count)+1) << teams[i].city << "| " << setw(6) << teams[i].foundingYear
                << "| " << setw(7) << teams[i].playerCount << "| " << setw(3)<<teams[i].tournamentWins << "  |\n";
    }
    cout << string(95, '-') << "\n";
}

unsigned short mostTournamentWins(Championship &champ) {
    unsigned short max = champ.teams[0].tournamentWins;
    for (int i = 1; i < champ.count; i++) {
        if (champ.teams[i].tournamentWins > max) max = champ.teams[i].tournamentWins;
    }
    return max;
}

void showMostTournamentWins(Championship &champ) {
    if (champ.count == 0) {
        cout << "No teams available to sort.\n";
        return;
    }
    unsigned short max = mostTournamentWins(champ);
    unsigned short foundCount=0;
    Team maxWinTeams[champ.count];
    cout << "Teams with " << max << " wins:\n";
    for (int i = 0; i < champ.count; i++) {
        if (champ.teams[i].tournamentWins == max) {
            maxWinTeams[foundCount] = champ.teams[i];
            foundCount++;
        }
    }
        printTeams(maxWinTeams, foundCount);
}

void showTeamsBelowPlayers(Championship &champ) {
    if (champ.count == 0) {
        cout << "No teams available to sort.\n";
        return;
    }
    cout << "Teams with < 16 players:\n";
    unsigned short foundCount=0;
    Team teamsBelowPlayers[champ.count];
    for (int i = 0; i < champ.count; i++) {
        if (champ.teams[i].playerCount < 16) {
            teamsBelowPlayers[foundCount] = champ.teams[i];
            foundCount++;
        }
    }
    if (foundCount!=0) {
        printTeams(teamsBelowPlayers, foundCount);
    }
    else {
        cout<<"No teams found"<<endl;
    }
}

void sortTeamsByRegNumberAsc(Championship &champ) {
    if (champ.count == 0) {
        cout << "No teams available to sort.\n";
        return;
    }
    cout<<"Sorting teams by registration number (Ascending)";
    for (int i=0; i<champ.count-1; i++) {
        bool swapped = false;
        for (int j=0;j<champ.count-i-1;j++) {
            if (champ.teams[j].regNum>champ.teams[j+1].regNum) {
                Team temp = champ.teams[j];
                champ.teams[j]=champ.teams[j+1];
                champ.teams[j+1]=temp;
                swapped=true;
            }
        }
        if (!swapped) {
            break;
        }
    }
    cout<<"\nSorted..."<<endl;
}

void displayWinnersAlphabetically(Championship &champ) {
    if (champ.count == 0) {
        cout << "No teams available to sort.\n";
        return;
    }

    cout << "\n--- REGISTERED WINNERS (A-Z) ---\n";
    unsigned short foundCount=0;
    Team teamsWithWins[champ.count];
    for (int i = 0; i < champ.count; i++) {
        if (champ.teams[i].tournamentWins > 0) {
            teamsWithWins[foundCount] = champ.teams[i];
            foundCount++;
        }
    }
    if (foundCount!=0) {
        for (int i = 0; i < foundCount - 1; i++) {
            bool swapped = false;
            for (int j = 0; j < foundCount - i - 1; j++) {
                if (strcmp(teamsWithWins[j].name, teamsWithWins[j + 1].name) > 0) {
                    Team temp = teamsWithWins[j];
                    teamsWithWins[j]=teamsWithWins[j+1];
                    teamsWithWins[j+1]=temp;
                    swapped=true;
                }
            }
            if (!swapped) {
                break;
            }
        }
        printTeams(teamsWithWins, foundCount);
    }
    else cout<< "No teams with previous wins found.\n";
}

void searchByCityAndYear(Championship &champ) {
    if (champ.count == 0) {
        cout << "No teams to search.\n";
        return;
    }
    cout << "Enter City: ";
    char inputCity[MAX_CITY_NAME_SIZE];
    validateString(inputCity,MAX_CITY_NAME_SIZE);

    unsigned short sYear;
    cout << "Enter Founding Year: ";
    validateUnsignedShort(sYear, 1800, 2025);

    cout << "\n--- Search Results ---\n";
    unsigned short foundCount=0;
    Team teamsFound[champ.count];
    for (int i = 0; i < champ.count; i++) {
        if (areStringsEqualCaseInsensitive(inputCity, champ.teams[i].city) && champ.teams[i].foundingYear == sYear) {
            teamsFound[foundCount] = champ.teams[i];
            foundCount++;
        }
    }
    if (foundCount!=0) {
        printTeams(teamsFound, foundCount);
    }
    else cout << "No teams match city '" << inputCity << "' and year " << sYear << ".\n";
}


void saveToBinaryFile(Championship &champ) {
    if (champ.count == 0) {
        ifstream in(champ.fileName, ios::binary);
        if (in) {
            unsigned short existingCount = 0;
            in.read(reinterpret_cast<char*>(&existingCount), sizeof(existingCount));
            in.close();
            if (existingCount > 0) {
                char confirm;
                cout << "\nWARNING: Your current team list is empty, but the save file has " << existingCount << " teams." << endl;
                cout << "Saving now will delete those teams. Proceed? (y/n): ";
                cin >> confirm;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                if (confirm != 'y' && confirm != 'Y') {
                    cout << "Save cancelled. Existing data preserved." << endl;
                    return;
                }
            }
        }
    }
    ofstream out(champ.fileName, ios::binary);
    if (!out) {
        cout << "\nError: Could not open file for writing." << endl;
        return;
    }
    out.write(reinterpret_cast<char*>(&champ.count), sizeof(champ.count));
    if (champ.count > 0) {
        out.write(reinterpret_cast<char*>(champ.teams), sizeof(Team) * champ.count);
    }
    cout << "Successfully saved " << champ.count << " teams to " << champ.fileName << endl;
    out.close();
}

void loadFromBinaryFile(Championship &champ) {
    ifstream in(champ.fileName, ios::binary);

    if (!in){
       cout<<"Error: Cant open file for  reading."<<endl;
        return;
    }
    unsigned short tempCount;
    in.read(reinterpret_cast<char *>(&tempCount), sizeof(tempCount));
    if (tempCount==0) {
        char confirm;
        cout << "\nWARNING: The save file exists but it is EMPTY." << endl;
        cout << "Do you still want to load it? (This will clear any current progress) (y/n): ";
        cin >> confirm;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (confirm != 'y' && confirm != 'Y') {
            cout << "Load cancelled. Keeping current data." << endl;
            in.close();
            return;
        }
    }
    champ.count = tempCount;
        if (champ.count>0) {
            in.read(reinterpret_cast<char *>(champ.teams), sizeof(Team) * champ.count);
        }
    cout<<"\nSucessfully loaded data from "<<champ.fileName<<endl;
    in.close();
}

void resetChampionship(Championship &champ) {
    champ.count = 0;
    ofstream out(champ.fileName, ios::binary | ios::trunc);
    if (out.is_open()){
        out.write(reinterpret_cast<char *>(&champ.count), sizeof(champ.count));
        out.close();
        cout << "\nChampionship deleted and file truncated successfully."<<endl;
    }
    else {
        cout << "\nError Could not access the file to truncate."<<endl;
    }
}


void organizeChampionship(Championship &champ) {
    if (champ.count < 2) {
        cout << "Not enough teams to start a championship (minimum 2)."<<endl;
        return;
    }

    for (int i = 0; i < champ.count; i++) {
        champ.teams[i].wins = 0;
        champ.teams[i].losses = 0;
        champ.teams[i].draws = 0;
    }

    for (int i = 0; i < champ.count-1; i++) {
        for (int j = i + 1; j < champ.count; j++) {
            int res = rand() % 3;
            if (res == 0) {
                champ.teams[i].losses++;
                champ.teams[j].wins++;
            } else if (res == 1) {
                champ.teams[i].draws++;
                champ.teams[j].draws++;
            } else {
                champ.teams[i].wins++;
                champ.teams[j].losses++;
            }
        }
    }
    cout << "Championship finished.\n";
}

void showChampionShipResults(Championship &champ) {
    if (champ.count == 0) {
        cout << "No teams to display" << endl;
        return;
    }

    Team sortedTeams[16];
    for (int i = 0; i < champ.count; i++) {
        sortedTeams[i] = champ.teams[i];
    }
    for (int i = 0; i < champ.count - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < champ.count - i - 1; j++) {
            int ptsJ = (sortedTeams[j].wins * 3) + sortedTeams[j].draws;
            int ptsNext = (sortedTeams[j+1].wins * 3) + sortedTeams[j+1].draws;
            if (ptsJ < ptsNext) {
                Team temp = sortedTeams[j];
                sortedTeams[j] = sortedTeams[j+1];
                sortedTeams[j+1] = temp;
                swapped=true;
            }
        }
        if (!swapped) {
            break;
        }
    }

    cout << "\n" << string(55, '-') << "\n";
    cout << "                CURRENT STANDINGS                \n";
    cout << string(55, '-') << "\n";
    cout << left << setw(findMaxNameLength(champ.teams,champ.count)+10) << "Team" << setw(6) << "W" << setw(6) << "D" << setw(6) << "L" << "Points\n";
    cout << string(55, '-') << "\n";

    for (int i = 0; i < champ.count; i++) {
        int pts = (sortedTeams[i].wins * 3) + sortedTeams[i].draws;
        cout << left << setw(findMaxNameLength(champ.teams,champ.count)+10) << sortedTeams[i].name
             << setw(6) << sortedTeams[i].wins
             << setw(6) << sortedTeams[i].draws
             << setw(6) << sortedTeams[i].losses
             << pts << " pts\n";
    }
    cout << string(55, '-') << endl;
}
