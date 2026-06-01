/*
    Project: Math Quiz Game
    Description:
    A console-based math quiz game that generates random arithmetic
    questions with different difficulty levels and operation types.
    The player answers a series of questions and receives a final score.

    Author: Jihed Khattat
*/

#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

enum enQuestionsLevel
{
    EasyLevel = 1,
    MedLevel = 2,
    HardLevel = 3,
    Mix = 4
};

enum enOperationType
{
    Add = 1,
    Sub = 2,
    Mult = 3,
    Div = 4,
    MixOp = 5
};

struct stQuestion
{
    int Number1 = 0;
    int Number2 = 0;
    enOperationType OperationType;
    enQuestionsLevel QuestionLevel;
    int CorrectAnswer = 0;
    int PlayerAnswer = 0;
    bool AnswerResult = false;
};

struct stQuiz
{
    stQuestion QuestionList[100];

    short NumberOfQuestions;
    enQuestionsLevel QuestionsLevel;
    enOperationType OpType;

    short NumberOfWrongAnswers = 0;
    short NumberOfRightAnswers = 0;

    bool Passed = false;
};

int RandomNumber(int From, int To)
{
    return rand() % (To - From + 1) + From;
}

string GetOpTypeSymbol(enOperationType OpType)
{
    switch (OpType)
    {
    case enOperationType::Add:
        return "+";

    case enOperationType::Sub:
        return "-";

    case enOperationType::Mult:
        return "x";

    case enOperationType::Div:
        return "/";

    default:
        return "Mix";
    }
}

enOperationType GetRandomOperationType()
{
    return (enOperationType)RandomNumber(1, 4);
}

string GetQuestionLevelText(enQuestionsLevel QuestionLevel)
{
    string arrQuestionLevelText[4] =
    {
        "Easy",
        "Medium",
        "Hard",
        "Mixed"
    };

    return arrQuestionLevelText[QuestionLevel - 1];
}

int SimpleCalculator(int Number1,
                     int Number2,
                     enOperationType OpType)
{
    switch (OpType)
    {
    case enOperationType::Add:
        return Number1 + Number2;

    case enOperationType::Sub:
        return Number1 - Number2;

    case enOperationType::Mult:
        return Number1 * Number2;

    case enOperationType::Div:
        return (Number2 != 0) ? Number1 / Number2 : 0;

    default:
        return Number1 + Number2;
    }
}

stQuestion GenerateQuestion(enQuestionsLevel QuestionLevel,
                            enOperationType OpType)
{
    stQuestion Question;

    if (QuestionLevel == enQuestionsLevel::Mix)
        QuestionLevel =
            (enQuestionsLevel)RandomNumber(1, 3);

    if (OpType == enOperationType::MixOp)
        OpType = GetRandomOperationType();

    Question.OperationType = OpType;

    switch (QuestionLevel)
    {
    case enQuestionsLevel::EasyLevel:
        Question.Number1 = RandomNumber(1, 10);
        Question.Number2 = RandomNumber(1, 10);
        break;

    case enQuestionsLevel::MedLevel:
        Question.Number1 = RandomNumber(10, 50);
        Question.Number2 = RandomNumber(10, 50);
        break;

    case enQuestionsLevel::HardLevel:
        Question.Number1 = RandomNumber(50, 100);
        Question.Number2 = RandomNumber(50, 100);
        break;
    }

    Question.CorrectAnswer =
        SimpleCalculator(
            Question.Number1,
            Question.Number2,
            Question.OperationType);

    Question.QuestionLevel = QuestionLevel;

    return Question;
}

void AskAndCorrectQuestionListAnswers(stQuiz& Quiz)
{
    for (short QuestionNumber = 0;
         QuestionNumber < Quiz.NumberOfQuestions;
         QuestionNumber++)
    {
        cout << "\nQuestion ["
             << QuestionNumber + 1
             << "/"
             << Quiz.NumberOfQuestions
             << "]\n";

        cout << Quiz.QuestionList[QuestionNumber].Number1
             << " "
             << GetOpTypeSymbol(
                    Quiz.QuestionList[QuestionNumber].OperationType)
             << " "
             << Quiz.QuestionList[QuestionNumber].Number2
             << " = ";

        cin >> Quiz.QuestionList[QuestionNumber].PlayerAnswer;

        if (Quiz.QuestionList[QuestionNumber].PlayerAnswer ==
            Quiz.QuestionList[QuestionNumber].CorrectAnswer)
        {
            cout << "Correct!\n";
            Quiz.NumberOfRightAnswers++;
        }
        else
        {
            cout << "Wrong! Correct Answer: "
                 << Quiz.QuestionList[QuestionNumber].CorrectAnswer
                 << endl;

            Quiz.NumberOfWrongAnswers++;
        }
    }

    Quiz.Passed =
        (Quiz.NumberOfRightAnswers >=
         Quiz.NumberOfWrongAnswers);
}

void PlayMathGame()
{
    constexpr short NumberOfQuestions = 5;

    stQuiz Quiz;

    Quiz.NumberOfQuestions = NumberOfQuestions;
    Quiz.QuestionsLevel = enQuestionsLevel::EasyLevel;
    Quiz.OpType = enOperationType::MixOp;

    for (short QuestionNumber = 0;
         QuestionNumber < Quiz.NumberOfQuestions;
         QuestionNumber++)
    {
        Quiz.QuestionList[QuestionNumber] =
            GenerateQuestion(
                Quiz.QuestionsLevel,
                Quiz.OpType);
    }

    AskAndCorrectQuestionListAnswers(Quiz);

    cout << "\nQuiz Completed!\n";
    cout << "Right Answers : "
         << Quiz.NumberOfRightAnswers << endl;

    cout << "Wrong Answers : "
         << Quiz.NumberOfWrongAnswers << endl;

    cout << (Quiz.Passed
        ? "You Passed the Quiz!\n"
        : "You Failed the Quiz!\n");
}

int main()
{
    srand((unsigned)time(nullptr));

    PlayMathGame();

    return 0;
}