#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cmath>
using namespace std;

enum enQuestionLevel { Easy = 1, Mid = 2, Hard = 3, Mix = 4 };
enum enQuestionType { Sum = 1, Sub = 2, Mul = 3, Div = 4, MixOp = 5 };

struct stQuestion {
    int num1 = 0;
    int num2 = 0;
    enQuestionType type;
    enQuestionLevel level;
    double userAnswer = 0.0;
    double rightAnswer = 0.0;
    bool answerIsRight = true;
};

struct stQuiz {
    stQuestion Question[100];
    int questionCount = 0;
    int rightAnswer = 0;
    int wrongAnswer = 0;
    enQuestionType type;
    enQuestionLevel level;
    bool status = false;
};

bool yesOrno(string message) {
    char answer = 'y';
    do
    {
        cout << message << endl;
        cin >> answer;
        if (answer == 'y' || answer == 'Y')
            return true;
        else if (answer == 'n' || answer == 'N')
            return false;
    } while (answer != 'y' || answer != 'Y' || answer != 'n' || answer != 'N');
}

int numInRange(int from, int to, string message) {
    int num = 0;
    do {
        cout << message << endl;
        cin >> num;
    } while ((num < from) || (num > to));
    return num;
}

int randomNum(int from, int to) {
    return rand() % (to - from + 1) + from;
}

double readQuestionAnswer() {
    double answer = 0.0;
    cin >> answer;
    return answer;
}

string printOp(enQuestionType type) {
    switch (type) {
    case enQuestionType::Sum:
        return "+";
    case enQuestionType::Sub:
        return "-";
    case enQuestionType::Mul:
        return "*";
    case enQuestionType::Div:
        return "/";
    case enQuestionType::MixOp:
        return "Mix";
    }
}

string printLevel(enQuestionLevel level) {
    string levels[4] = { "Easy", "Mid", "Hard", "Mix" };
    return levels[level - 1];
}

double simpleCalculator(enQuestionType type, int num1, int num2) {
    switch (type)
    {
    case enQuestionType::Sum:
        return num1 + num2;
    case enQuestionType::Sub:
        return num1 - num2;
    case enQuestionType::Mul:
        return num1 * num2;
    case enQuestionType::Div:
        return static_cast<double>(num1) / num2;
    default:
        return num1 + num2;
    }
}

enQuestionLevel getRandomLevel() {
    return enQuestionLevel(randomNum(1, 3));
}

enQuestionType getRandomType() {
    return enQuestionType(randomNum(1, 4));
}

enQuestionLevel selectLevel(int num) {
    return enQuestionLevel(num);
}

enQuestionType selectType(int num) {
    return enQuestionType(num);
}

// Create one question and calculate its correct answer.
stQuestion fillQuestion(enQuestionLevel level, enQuestionType type) {
    stQuestion question;
    if (type == enQuestionType::MixOp) {
        type = getRandomType();
    }
    if (level == enQuestionLevel::Mix) {
        level = getRandomLevel();
    }
    question.type = type;

    switch (level) {
    case enQuestionLevel::Easy:
        question.num1 = randomNum(1, 10);
        question.num2 = randomNum(1, 10);
        question.level = level;
        question.rightAnswer = simpleCalculator(type, question.num1, question.num2);
        return question;
    case enQuestionLevel::Mid:
        question.num1 = randomNum(10, 50);
        question.num2 = randomNum(10, 50);
        question.rightAnswer = simpleCalculator(type, question.num1, question.num2);
        question.level = level;
        return question;
    case enQuestionLevel::Hard:
        question.num1 = randomNum(50, 100);
        question.num2 = randomNum(50, 100);
        question.level = level;
        question.rightAnswer = simpleCalculator(type, question.num1, question.num2);
        return question;
    }
}

// Fill the quiz array with the requested number of questions.
void fillQuizQuestions(stQuiz& quiz) {
    for (int questionNum = 0; questionNum < quiz.questionCount; questionNum++) {
        quiz.Question[questionNum] = fillQuestion(quiz.level, quiz.type);
    }
}

// Display one question for the player.
void printQuestion(stQuiz& quiz, int questionNum) {
    cout << "[Question : " << questionNum + 1 << "/" << quiz.questionCount << "\n";
    cout << quiz.Question[questionNum].num1 << endl;
    cout << printOp(quiz.Question[questionNum].type);
    cout << quiz.Question[questionNum].num2 << endl;
    cout << "\n----------------------\n";
}

// Check the player's answer and update the quiz score.
void checkAnswer(stQuiz& quiz, int questionNum) {
    if (fabs(quiz.Question[questionNum].rightAnswer - quiz.Question[questionNum].userAnswer) > 1e-9) {
        quiz.Question[questionNum].answerIsRight = false;
        quiz.wrongAnswer++;
        cout << "Wrong answer :-(\n";
        cout << "The Right Answer is " << quiz.Question[questionNum].rightAnswer << endl;
        system("color 4F");
    }
    else
    {
        quiz.Question[questionNum].answerIsRight = true;
        quiz.rightAnswer++;
        cout << "Right answer :-)\n";
        system("color AF");
    }
}

// Ask all quiz questions and calculate the final pass/fail status.
void askTheResult(stQuiz& quiz) {
    for (int questionNum = 0; questionNum < quiz.questionCount; questionNum++) {
        printQuestion(quiz, questionNum);
        quiz.Question[questionNum].userAnswer = readQuestionAnswer();
        checkAnswer(quiz, questionNum);
    }
    quiz.status = (quiz.rightAnswer >= quiz.wrongAnswer);
}

string getFinalResult(bool status) {
    if (status)
        return "Pass";
    else
        return "Fail";
}

// Print the summary of the completed quiz.
void printQuiz(stQuiz result) {
    cout << "\n\n_________________________\n\n";
    cout << "Number Of Questions    : " << result.questionCount << endl;
    cout << "Question Level         : " << printLevel(result.level) << endl;
    cout << "OP Type                : " << printOp(result.type) << endl;
    cout << "Number Of Right Answer : " << result.rightAnswer << endl;
    cout << "Number Of Wrong Answer : " << result.wrongAnswer << endl;
    cout << "Result                 : " << getFinalResult(result.status);
    cout << "\n\n_________________________\n\n";
}

void clearScreen() {
    system("cls");
    system("color 0F");
}

stQuiz fillQuiz() {
    stQuiz quiz;
    quiz.questionCount = numInRange(1, 10, "Please enter number from 1 to 10\n");
    quiz.type = selectType(numInRange(1, 5, "Please enter Type \n [1]Sum [2]Sub [3]Mult [4]Div [5]Mix\n"));
    quiz.level = selectLevel(numInRange(1, 4, "Select Level \n [1] Easy  [2] Mid [3] Hard  [4] Mix\n"));

    fillQuizQuestions(quiz);
    askTheResult(quiz);
    printQuiz(quiz);

    return quiz;
}

void playGame() {
    do {
        clearScreen();
        fillQuiz();
    } while (yesOrno("Do You Want play again ? Y/N? "));
}

int main() {
    srand(static_cast<unsigned int>(time(NULL)));
    playGame();
    return 0;
}
