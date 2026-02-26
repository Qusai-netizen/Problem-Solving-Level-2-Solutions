#include <iostream>
#include <vector>
using namespace std;

enum enWinner
{
    DRAW,
    USER,
    ROBOT
};

// Asistant Funstions
int randomInRange(int From, int To)
{
    return (rand() % (To - From + 1)) + From;
}

int readPos(string message, int lowerBorder = 1, int highestBorder = 10)
{
    int pos;

    do
    {
        cout << "\n"
             << message;
        cin >> pos;
    } while (pos < 0 || (pos < lowerBorder || pos > highestBorder));

    return pos;
}

void toLower(string &txt)
{
    for (char &c : txt)
        c = tolower(static_cast<unsigned char>(c));
}

// Game Functions
enWinner isUserWinner(int user, int robot)
{
    if (user == robot)
        return enWinner::DRAW;

    if (((user + 1) % 3) == robot)
        return enWinner::ROBOT;

    return enWinner::USER;
}

void printWinner(enWinner &winner)
{
    if (winner != enWinner::DRAW)
    {
        cout << "\nThe winner is: ";
        if (winner == enWinner::USER)
        {
            system("color 2F");
            cout << "the user";
        }
        else
        {
            cout << "\a";
            system("color 4F");
            cout << "the robot";
        }
    }
    else
    {
        system("color 6F");
        cout << "\n\nDraw";
    }
    cout << "\n___________________________________";
}

void showRoundResult(int &roundRank, short &user, short &robot, string gamechoices[], enWinner &winner)
{
    cout << "\n\n";
    cout << "_____________Round [" << roundRank << "]_____________\n";
    cout << "User chose: " << gamechoices[user];
    cout << "\nRobot chose: " << gamechoices[robot];

    // Identifing the winner
    winner = isUserWinner(user, robot);

    // Showing the winner
    printWinner(winner);
}

void startRound(int &roundRank, short &user, short &robot, string gamechoices[], enWinner &winner)
{
    cout << "\n\nRound [" << roundRank << "] begins:\n";

    do
    {
        user = readPos("Enter a number (1- rock, 2- paper, 3- scissor): ");
    } while (user > 3 || user < 1);

    // To fit indexing (0, 2)
    --user;

    robot = randomInRange(0, 2);

    showRoundResult(roundRank, user, robot, gamechoices, winner);
}

void updateFinalResult(enWinner &winner, vector<int> &finalResult)
{
    ++finalResult[winner];
}

void gameOver(const vector<int> &finalResult, int &rounds)
{

    cout << "\n";
    cout << "\n";
    cout << "\n";

    cout << "\t";

    cout << "______________________________________________________________________________";

    cout << "\n";
    cout << "\n";
    cout << "\t";

    cout << "\t\t\t * * * G A M E O V E R * * *";

    cout << "\n";
    cout << "\t";

    cout << "______________________________________________________________________________";

    cout << "\n";
    cout << "\n";
    cout << "\t";

    cout << "_______________________________ [ Game Result ] ______________________________";

    cout << "\n";
    cout << "\n";
    cout << "\t";

    cout << "Game rounds: " << rounds;

    cout << "\n";
    cout << "\t";

    cout << "Draws      : " << finalResult[0];

    cout << "\n";
    cout << "\t";

    cout << "User wins  : " << finalResult[1];

    cout << "\n";
    cout << "\t";

    cout << "Robot wins : " << finalResult[2];

    cout << "\n";
    cout << "\t";

    cout << "______________________________________________________________________________";

    cout << "\n";
    cout << "\n";
}

void changeBool(string message, bool &state, bool caseSensitive = 0, string boolTrue = "y", string boolFalse = "n")
{
    string answer;
    if (!caseSensitive)
    {
        toLower(boolTrue);
        toLower(boolFalse);
    }

    do
    {
        cout << "\n\n\t"
             << message;
        cin >> answer;

        if (!caseSensitive)
            toLower(answer);

    } while (answer != boolTrue && answer != boolFalse);

    if (answer == boolTrue)
        state = 1;
    else
        state = 0;
}

void startGame()
{
    string gamechoices[3] = {"rock", "paper", "scissor"};
    short user, robot;
    enWinner winner;
    vector<int> finalResult(3);
    bool continuePlaying = 1;
    while (continuePlaying)
    {
        int rounds = readPos("\nHow many rounds you want to play(1, 10)? ");
        for (int i = 1; i <= rounds; ++i)
        {
            startRound(i, user, robot, gamechoices, winner);

            // Updating the final result
            updateFinalResult(winner, finalResult);
        }

        // Showing final result when all rounds are ended
        gameOver(finalResult, rounds);

        changeBool("Do you want to continue playing Y/N? ", continuePlaying);
        if (!continuePlaying)
            cout << "\n\nHave a good time, god willing :)";
        else
            system("cls");
    }
}

int main()
{
    srand((unsigned)time(NULL));

    startGame();

    return 0;
}