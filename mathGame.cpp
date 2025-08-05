#include <iostream>
#include <cstdlib>
#include <ctime>
#include "mylibrary.h"
using namespace std;

enum enQuestionLevel
{
    Easy = 1,
    Med = 2,
    Hard = 3,
    MixLevel = 4
};

enum enOperationType
{
    Add = 1,
    Mul = 2,
    Sub = 3,
    Div = 4,
    Mix = 5
};

struct stQuizzInfo
{
    int quizzQuestions = 0;
    int questionNum1 = 0;
    int questionNum2 = 0;
    float rightAnswer = 0;
    float playerAnswer = 0;
    enQuestionLevel questionLevel;
    enOperationType operationType;
    char operationCharacter;
};

struct stQuizzResult
{
    int nbOfQuizzQuestions = 0;
    int nbOfPlayerRigthAnswers = 0;
    int nbOfPlayerWrongAnswers = 0;
    string opTypeName = "";
    bool isPassed = false;
};

short readHowManyQuestions()
{
    short nbOfQuestions = 0;
    cout << "Enter How Many Questions Do You want : " << endl;
    cin >> nbOfQuestions;
    return nbOfQuestions;
}

enQuestionLevel readQuestionLevel()
{
    short questionLevel;
    cout << "\nChoose Questions Level: [1]Easy , [2]Medium, [3]Hard, [4]MixLevl ?" << endl;
    cin >> questionLevel;
    return (enQuestionLevel)questionLevel;
}

enOperationType readOperationType()
{
    short operationType;
    cout << "\nChoose Yoyr're Preffered Operation Type : [1]Add, [2]Mul, [3]Sub, [4]Div, [5]Mix ?" << endl;
    cin >> operationType;
    return (enOperationType)operationType;
}

string GetOpTypeName(enOperationType opType)
{
    string operationName[5] = {"Add", "Mul", "Sub", "Div", "Mix"};
    return operationName[opType - 1];
}

char GetOpTypeChar(enOperationType opType)
{
    char operationCharacters[4] = {'+', '*', '-', '/'};
    if (opType > 4)
    {
        return operationCharacters[mylibrary::GenerateRandomNum(1, 4) - 1];
    }

    return operationCharacters[opType - 1];
}

/// @brief 
/// @param level 
/// @return 
int GetRandomNumAtLevel(enQuestionLevel level)
{
    switch (level)
    {
    case Easy:
        return mylibrary::GenerateRandomNum(1, 9);
        break;
    case Med:
        return mylibrary::GenerateRandomNum(10, 99);
        break;
    case Hard:
        return mylibrary::GenerateRandomNum(100, 500);
        break;
    case MixLevel:
        return mylibrary::GenerateRandomNum(mylibrary::GenerateRandomNum(1, 20), mylibrary::GenerateRandomNum(1, 500));
    }
}

int calcRightAnswer(int num1, int num2, char opTypeCharacter)
{
    switch (opTypeCharacter)
    {
    case '+':
        return num1 + num2;
    case '*':
        return num1 * num2;
    case '-':
        return num1 - num2;
    case '/':
        return num1 / num2;
    }
}

void showQuestionResult(stQuizzInfo quizz, stQuizzResult &QuizzResult)
{
    int rightAnswer = calcRightAnswer(quizz.questionNum1, quizz.questionNum2, quizz.operationCharacter);
    if (quizz.playerAnswer == rightAnswer)
    {
        cout << "\nAwesome!!! You're Answer is Correct :-) " << endl;
        QuizzResult.nbOfPlayerRigthAnswers++;
    }
    else
    {
        cout << "\nWrong Answer :-(" << endl;
        cout << "The Right Answer is : " << rightAnswer << endl;
        QuizzResult.nbOfPlayerWrongAnswers++;
    }
}

void printQuestion(int question, stQuizzInfo &quizz)
{
    cout << "\nQuestion [" << to_string(question) << "/" << to_string(quizz.quizzQuestions) << "]" << endl
         << endl;
    cout << quizz.questionNum1 << endl;
    cout << quizz.questionNum2 << "  " << quizz.operationCharacter << endl;
    cout << "----------------" << endl;
    cin >> quizz.playerAnswer;
}

void showQuestion(int question, stQuizzInfo quizz, stQuizzResult &QuizzResult)
{
    quizz.questionNum1 = GetRandomNumAtLevel(quizz.questionLevel);
    quizz.questionNum2 = GetRandomNumAtLevel(quizz.questionLevel);
    quizz.operationCharacter = GetOpTypeChar(quizz.operationType);

    printQuestion(question, quizz);
    showQuestionResult(quizz, QuizzResult);
}

void displayQuizzQuestions(stQuizzInfo &quizzInfo, stQuizzResult &questionResults)
{
    for (int question = 1; question <= quizzInfo.quizzQuestions; question++)
    {
        showQuestion(question, quizzInfo, questionResults);
    }
}

bool isPassedTheQuizz(int rightAnswers, int wrongAnswers)
{
    return rightAnswers > wrongAnswers;
}

void showEndGame(stQuizzResult quizzResult)
{
    if (isPassedTheQuizz(quizzResult.nbOfPlayerRigthAnswers, quizzResult.nbOfPlayerWrongAnswers))
    {
        system("color 2F");
        cout << "\n\t\t*******************You Passed :-)*******************" << endl;
        cout << "\t\t****************************************************" << endl;
    }
    else
    {
        system("color 4F");
        cout << "\n\t\t*******************You Failed ! :-(*****************" << endl;
        cout << "\t\t****************************************************" << endl;
    }
    cout << "\t\t____________________________________________________" << endl;
    cout << "\n\t\t____________________Game Results____________________" << endl;
    cout << "\t\tQuestions : " << quizzResult.nbOfQuizzQuestions << endl;
    cout << "\t\tright Answers : " << quizzResult.nbOfPlayerRigthAnswers << endl;
    cout << "\t\tWrong Answers : " << quizzResult.nbOfPlayerWrongAnswers << endl;
    cout << "\t\t____________________________________________________" << endl;
    cout << "\n\t\t____________________________________________________" << endl;
}

stQuizzInfo playQuizz(short nbOfQuestions, stQuizzResult &QuizzResult)
{
    stQuizzInfo quizzInfo;

    quizzInfo.quizzQuestions = nbOfQuestions;
    QuizzResult.nbOfQuizzQuestions = nbOfQuestions;
    quizzInfo.questionLevel = readQuestionLevel();
    quizzInfo.operationType = readOperationType();
    QuizzResult.opTypeName = GetOpTypeName(quizzInfo.operationType);

    return quizzInfo;
}

void startGame()
{
    char playAgain = 'y';
    stQuizzInfo quizzInfo;
    stQuizzResult QuizzResult;
    do
    {
        system("color 0F");
        quizzInfo = playQuizz(readHowManyQuestions(), QuizzResult);
        displayQuizzQuestions(quizzInfo, QuizzResult);
        showEndGame(QuizzResult);
        cout << "\nDo You Want to play again ? y or n" << endl;
        cin >> playAgain;
    } while (playAgain == 'y' || playAgain == 'Y');
    system("color 0F");
}

int main()
{
    srand((unsigned)time(NULL));
    startGame();

    return 0;
}