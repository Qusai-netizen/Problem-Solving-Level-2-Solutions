#include <iostream>

using namespace std;

enum class enLevel
{
    EASY,
    MED,
    HARD,
    MIX
};
enum class enOperationType
{
    ADD,
    SUB,
    MUL,
    DIV,
    MIX
};

enum class enBackgroundColor
{
    BLACK = 0,
    GREEN = 2,
    RED = 4
};

struct QuestionsInfo
{
    short questionsNum, currentQues = 1;

    enLevel level;
    enOperationType opType;

    short firstNum, secondNum;
    short rightAnswer, UserAnswer;

    short rightAnswers = 0, wrongAnswers = 0;

    bool isLevelMix = 0;
    bool isOperationMix = 0;

    bool isUserAnswerRight;
};

// Asistant Funtions
int readNum(string message, int lowerBorder = 1, int highestBorder = 1000)
{
    int num;
    do
    {
        cout << "\n";
        cout << message;
        cin >> num;
    } while (num < lowerBorder || num > highestBorder);
    return num;
}

int randomInRange(int From, int To)
{
    return (rand() % (To - From + 1)) + From;
}

void backgroundColor(enBackgroundColor color)
{
    string colorSet = "color " + to_string(static_cast<int>(color)) + "F";
    system(colorSet.c_str());
}

void toLower(string &txt)
{
    for (char &c : txt)
        c = tolower(static_cast<unsigned char>(c));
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


// Program Functions
void genTwoNumsbyLevel(QuestionsInfo &quesinfo)
{
    short startRange, endRange;

    if (quesinfo.level == enLevel::EASY)
    {
        startRange = 1;
        endRange = 10;
    }
    else if (quesinfo.level == enLevel::MED)
    {
        startRange = 10;
        endRange = 50;
    }
    else
    {
        startRange = 50;
        endRange = 100;
    }
    quesinfo.firstNum = randomInRange(startRange, endRange);
    quesinfo.secondNum = randomInRange(startRange, endRange);
}

void calcOperands(QuestionsInfo &quesinfo)
{
    switch (quesinfo.opType)
    {
    case enOperationType::ADD:
        quesinfo.rightAnswer = quesinfo.firstNum + quesinfo.secondNum;
        break;

    case enOperationType::SUB:
        quesinfo.rightAnswer = quesinfo.firstNum - quesinfo.secondNum;
        break;

    case enOperationType::MUL:
        quesinfo.rightAnswer = quesinfo.firstNum * quesinfo.secondNum;
        break;

    case enOperationType::DIV:
        quesinfo.rightAnswer = quesinfo.firstNum / quesinfo.secondNum;
        break;

    default:
        quesinfo.rightAnswer = -7777;
    }
}

void generateQues(QuestionsInfo &quesinfo)
{
    if (quesinfo.level == enLevel::MIX)
        quesinfo.isLevelMix = 1;

    if (quesinfo.opType == enOperationType::MIX)
        quesinfo.isOperationMix = 1;

    if (quesinfo.isLevelMix)
        quesinfo.level = (enLevel)randomInRange(0, 2);

    if (quesinfo.isOperationMix)
        quesinfo.opType = (enOperationType)randomInRange(0, 3);

    genTwoNumsbyLevel(quesinfo);
    calcOperands(quesinfo);
}

void showQues(QuestionsInfo &quesinfo)
{
    char op[4] = {'+', '-', '*', '/'};

    cout << "\n\n";
    cout << "Question [" << quesinfo.currentQues << "/" << quesinfo.questionsNum << "]";
    cout << "\n\n";
    cout << quesinfo.firstNum;
    cout << "\n";
    cout << quesinfo.secondNum;
    cout << " ";
    cout << op[static_cast<int>(quesinfo.opType)];
    cout << "\n";
    cout << "_____________";
}

void userResultSet(QuestionsInfo &quesinfo)
{
    quesinfo.isUserAnswerRight = quesinfo.UserAnswer == quesinfo.rightAnswer;
    
    if (quesinfo.isUserAnswerRight)
        ++quesinfo.rightAnswers;
    else
        ++quesinfo.wrongAnswers;
}

void showUserResult(QuestionsInfo &quesinfo)
{
    cout << "\n";
    if (quesinfo.isUserAnswerRight)
    {
        cout << "Right answer :-)";
        backgroundColor(enBackgroundColor::GREEN);
    }
    else
    {
        cout << "Wrong answer :-(";
        backgroundColor(enBackgroundColor::RED);
        cout << '\a';
        cout << "\nRight answer is: " << quesinfo.rightAnswer;
    }
}

void showFinalResult(QuestionsInfo &quesinfo)
{
    string levels[4] = {"Easy", "Medium", "Hard", "Mix"};
    string operationTypes[5] = {"Sum", "Sub", "Mul", "Div", "Mix"};

    if (quesinfo.isLevelMix)
        quesinfo.level = enLevel::MIX;

    if (quesinfo.isOperationMix)
        quesinfo.opType = enOperationType::MIX;

    cout << "\n";

    cout << "_________________________";

    cout << "\n";
    cout << "\n";

    cout << "Final result is pass :-)";

    cout << "\n";

    cout << "_________________________";

    cout << "\n";
    cout << "\n";

    cout << "Number of questions    : " << quesinfo.questionsNum;
    cout << "\n";
    cout << "Questions level        : " << levels[static_cast<int>(quesinfo.level)];
    cout << "\n";
    cout << "Optype                 : " << operationTypes[static_cast<int>(quesinfo.opType)];
    cout << "\n";
    cout << "Number of right answers: " << quesinfo.rightAnswers;
    cout << "\n";
    cout << "Number of wrong answers: " << quesinfo.wrongAnswers;

    cout << "\n";

    cout << "_________________________";

    cout <<"\n";
}

void startPro()
{
    bool continuePlaying = 1;

    QuestionsInfo quesinfo;

    do
    {
        quesinfo.questionsNum = readNum("How many questions you want to answer? ");
        quesinfo.level = (enLevel)(readNum("Enter operation's level [1] Easy [2] Medium [3] Hard [4] Mix: ", 1, 4) - 1);
        quesinfo.opType = (enOperationType)(readNum("Enter operation's Type [1] Sum [2] Sub [3] Mul [4] Div [5] Mix: ", 1, 5) - 1);
        for (; quesinfo.currentQues <= quesinfo.questionsNum; ++quesinfo.currentQues)
        {
            generateQues(quesinfo);

            showQues(quesinfo);

            quesinfo.UserAnswer = readNum("", -7777, 7777);

            userResultSet(quesinfo);

            showUserResult(quesinfo);
        }

        showFinalResult(quesinfo);

        changeBool("Do you want to continue playing Y/N? ", continuePlaying);
        if (!continuePlaying)
            cout << "\n\nHave a good time, god willing :)";
        else
        {
            system("cls");
            backgroundColor(enBackgroundColor::BLACK);
            quesinfo.currentQues = 1;
            quesinfo.rightAnswers = 0;
            quesinfo.wrongAnswers = 0;
        }
    } while (continuePlaying);
}

int main()
{
    srand((unsigned)time(NULL));

    startPro();
    return 0;
}