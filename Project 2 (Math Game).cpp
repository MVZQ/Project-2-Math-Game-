#include <iostream>

using namespace std;

enum enQuesitonLevel { Easy = 1, Med = 2, Hard = 3, Mix1 = 4 };

enum enOprationType { Add = 1, Sub = 2, Mul = 3, Div = 4, Mix2 = 5 };

struct stQuestion
{
    short GameQuestions = 0;
    enQuesitonLevel QuestionsLevel;
    enOprationType OprationType;
    
};

struct stGameResults
{
    short Questionsnumber = 0;
    enQuesitonLevel QuestionsLevel;
    enOprationType OprationType;
    short RigthAnswer = 0;
    short Wronganswer = 0;
};

int RandomNumber(int From, int To)
{
    //Function to generate a random number
    int RandNum = rand() % (To - From + 1) + From;
    return RandNum;
}



void ResetScreen()
{
    system("cls");
    system("color 0F");
}

short HowManyQuestions()
{
    int GameQuestions = 1;

    do
    {
        cout << "How Many Questions do you wsnt to answer ? ";
        cin >> GameQuestions;

    } while (GameQuestions <= 0 );

    return GameQuestions;
}

enQuesitonLevel ReadQuesitonLevel()
{
    short Choice = 1;

    do
    {
        cout << "Entere Quesiton Level [1] Easy, [2] Med, [3] Hard, [4] Mix ? ";
        cin >> Choice;

    } while (Choice < 1 || Choice > 4);

    return (enQuesitonLevel)Choice;
}

enOprationType ReadOprationType()
{
    short Choice = 1;

    do
    {
        cout << "Entere Opration Type [1] Add, [2] Sub, [3] Mul, [4] Div, [5] Mix ? ";
        cin >> Choice;

    } while (Choice < 1 || Choice > 5);

    return (enOprationType)Choice;
}

//Return Mix Oprations Type & Quesiton Level
enOprationType GetRandomOprationType()
{
    return (enOprationType)RandomNumber(1, 4);
}
enQuesitonLevel GetRandomQuesitonLevel()
{
    return (enQuesitonLevel)RandomNumber(1, 3);
}

short GetNumber(enQuesitonLevel QuesitonLevel)
{
    switch (QuesitonLevel)
    {
    case enQuesitonLevel::Easy:
        return RandomNumber(1, 10);
    case enQuesitonLevel::Med:
        return RandomNumber(1, 50);
    case enQuesitonLevel::Hard:
        return RandomNumber(1, 100);
    case enQuesitonLevel::Mix1:
        return GetNumber(GetRandomQuesitonLevel());
    }
}

char GetOprationType(enOprationType OprationType)
{
    switch (OprationType)
    {
    case enOprationType::Add:
        return '+';

    case enOprationType::Sub:
        return '-';

    case enOprationType::Mul:
        return 'x';

    case enOprationType::Div:
        return '/';

    case enOprationType::Mix2:
        return GetOprationType(GetRandomOprationType());
    }
}


    

char OprationTypeName(enOprationType Choice)
{
    char arrChoiceName[4] = { '+','-','*','/'};

    return arrChoiceName[Choice - 1];
}


int Calculate(short Number1, short Number2, char OpType)
{
        if (OpType == '+')
        {
            return Number1 + Number2;
        }
        else if (OpType == '-')
        {
            return Number1 - Number2;
        }
        else if (OpType == 'x')
        {
            return Number1 * Number2;
        }
        else if (OpType == '/')
        {
            return Number1 / Number2;
        }
}


bool Quizz(stQuestion Question)
{
    short Answer = 0, Result = 0;
    char Opration = GetOprationType(Question.OprationType);

    short Question1 =  GetNumber(Question.QuestionsLevel);
    short Question2 = GetNumber(Question.QuestionsLevel);

    cout << endl << Question1 << endl;
    cout << Question2 << " " << Opration << endl;
    cout << "_____________________\n";

    Result = Calculate(Question1, Question2, Opration);

    cin >> Answer;

    if (Answer == Result)
    {
        system("color 2F");//turn Screen to Green
        cout << "Rirht Answer :-)";
        return true;
    }
    else 
    {
        system("color 4F");//turn Screen to Red
        cout << "\a";
        cout << "Wrong Answer :-(\n";
        cout << "The Right Answer is " << Result << endl;
        return false;
    }

   
}

string GetQuestionsLevel(enQuesitonLevel QuesitonLevel)
{
    string arrWinnerName[4] = { "Easy","Med","Hard","Mix" };

    return arrWinnerName[QuesitonLevel - 1];
}

string GetOprationTypeName(enOprationType OprationType)
{
    string arrWinnerName[5] = { "+","-","x","/","Mix" };

    return arrWinnerName[OprationType - 1];
}



stGameResults FillGameResults(stQuestion Question, short RigthAnswer, short Wronganswer)
{
    stGameResults GameResults;

    GameResults.Questionsnumber = Question.GameQuestions;
    GameResults.QuestionsLevel = Question.QuestionsLevel;
    GameResults.OprationType = Question.OprationType;
    GameResults.RigthAnswer = RigthAnswer;
    GameResults.Wronganswer = Wronganswer;


    return GameResults;
}

stGameResults PlayGame(stQuestion RoundInfo)
{
    short RigthAnswer = 0, Wronganswer = 0;


    for (short GameRound = 1; GameRound <= RoundInfo.GameQuestions; GameRound++)
    {
        cout << "\nQuestion [" << GameRound << "/" << RoundInfo.GameQuestions << "]\n";

        bool Check = Quizz(RoundInfo);

        if (Check)
        {
            RigthAnswer++;
        }
        else {
            Wronganswer++;
        }
    }

    return FillGameResults(RoundInfo, RigthAnswer, Wronganswer);
    
}

void ShowFinalResultScreen(stGameResults Result)
{
    
    cout << "\n____________________________________________________\n\n";

    if (Result.RigthAnswer >= Result.Wronganswer)
    {
        cout << "\tFinal Results is Pass :-)";
        system("color 2F");//turn Screen to Green
    }
    else // if (Result.RigthAnswer < Result.Wronganswer)
    {
        cout << "\tFinal Results is Fial :-(";
        system("color 4F");//turn Screen to Red
        cout << "\a";
    }
    cout << "\n____________________________________________________\n\n";

}


void ShowFinalGameResults(stGameResults GameResults)
{
    cout << "Number of Questions: " << GameResults.Questionsnumber << endl;
    cout << "Questions Level    : " << GetQuestionsLevel(GameResults.QuestionsLevel) << endl;
    cout << "Op Type            : " << GetOprationTypeName(GameResults.OprationType) << endl;
    cout << "Number of Right Answers: " << GameResults.RigthAnswer << endl;
    cout << "Number of Wrong Answers: " << GameResults.Wronganswer << endl;
    cout << "____________________________________________________\n\n";
}

void StartGame()
{
    char PlayAgian = 'Y';

    do
    {
        ResetScreen();
        stQuestion RoundInfo;

        RoundInfo.GameQuestions = HowManyQuestions();
        RoundInfo.QuestionsLevel = ReadQuesitonLevel();
        RoundInfo.OprationType = ReadOprationType();

        stGameResults GameResult = PlayGame(RoundInfo);
        ShowFinalResultScreen(GameResult);
        ShowFinalGameResults(GameResult);

        cout << endl << "Do you want to play agien ? Y / N ? ";
        cin >> PlayAgian;

    } while (PlayAgian == 'Y' || PlayAgian == 'y');
}


int main()
{
    //Seeds the random number generator in C++ called only once
    srand((unsigned)time(NULL));

    StartGame();
}