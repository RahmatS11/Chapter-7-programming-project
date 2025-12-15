#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

const int NUM_QUESTIONS = 20;
const double PASS_PERCENT = 70.0;

// Function prototypes
void getAnswers(const string& filename, char answers[], int size);
int gradeExam(const char key[], const char student[], int size,
    int missedQuestions[], char missedPairs[][2]);
void writeReport(const int missedQuestions[], const char missedPairs[][2],
    int numMissed, int size);

int main() {
    char correct[NUM_QUESTIONS];
    char student[NUM_QUESTIONS];

    int missedQuestions[NUM_QUESTIONS];   // stores question numbers (1-20) for missed
    char missedPairs[NUM_QUESTIONS][2];   // [][0] = correct  [][1] = student

    getAnswers("CorrectAnswers.txt", correct, NUM_QUESTIONS);
    getAnswers("StudentAnswers.txt", student, NUM_QUESTIONS);

    int numMissed = gradeExam(correct, student, NUM_QUESTIONS, missedQuestions, missedPairs);
    writeReport(missedQuestions, missedPairs, numMissed, NUM_QUESTIONS);

    return 0;
}

/*
Function getAnswers
Purpose   Reads exam answers from a file into an array.
Params  
 - filename: name of file to read
 - answers : array to fill (by reference)
 - size    : number of answers to read
Returns : none
Preconditions: File exists and contains at least 'size' lines with A/B/C/D.
Postconditions: answers[] is filled with uppercase letters.
Side effects: Program terminates if file cannot be opened.
*/
void getAnswers(const string& filename, char answers[], int size) {
    ifstream fin(filename);
    if (!fin) {
        cout << "Error: Could not open file: " << filename << endl;
        exit(1);
    }

    for (int i = 0; i < size; i++) {
        fin >> answers[i];

        // Force uppercase if needed
        if (answers[i] >= 'a' && answers[i] <= 'z') {
            answers[i] = char(answers[i] - 'a' + 'A');
        }
    }

    fin.close();
}

/*
Function gradeExam
Purpose   Compares key answers and student answers and records missed questions.
Params   
 - key              correct answers array
 - student          student answers array
 - size             number of questions
 - missedQuestions  output array of missed question numbers (1-based)
 - missedPairs      output 2D array: correct vs student for each miss
Returns : number of incorrect answers
Preconditions: key and student arrays are filled with answers.
Postconditions: missedQuestions and missedPairs updated for each incorrect answer.
*/
int gradeExam(const char key[], const char student[], int size,
    int missedQuestions[], char missedPairs[][2]) {
    int missCount = 0;

    for (int i = 0; i < size; i++) {
        if (student[i] != key[i]) {
            missedQuestions[missCount] = i + 1;     // question number (1-20)
            missedPairs[missCount][0] = key[i];     // correct
            missedPairs[missCount][1] = student[i]; // student
            missCount++;
        }
    }

    return missCount;
}

/*
Function: writeReport
Purpose : Prints missed questions list, totals, percent grade, and pass/fail.
Params  :
 - missedQuestions  array of missed question numbers
 - missedPairs      2D array holding correct and student answers for misses
 - numMissed        number of missed questions
 - size             total number of questions
Returns : none
*/
void writeReport(const int missedQuestions[], const char missedPairs[][2],
    int numMissed, int size) {

    int numCorrect = size - numMissed;
    double percent = (double(numCorrect) / double(size)) * 100.0;
    bool passed = (percent >= PASS_PERCENT);

    cout << "Exam Grader Report" << endl;
    cout << "------------------" << endl;

    if (numMissed > 0) {
        cout << "Questions Missed (Question # / Correct / Your Answer)" << endl;
        for (int i = 0; i < numMissed; i++) {
            cout << "Q" << setw(2) << missedQuestions[i]
                << "   " << missedPairs[i][0]
                << "        " << missedPairs[i][1] << endl;
        }
    }
    else {
        cout << "No questions missed." << endl;
    }

    cout << endl;
    cout << "Total Missed: " << numMissed << " out of " << size << endl;
    cout << "Percent Correct: " << fixed << setprecision(1) << percent << "%" << endl;
    cout << "Result: " << (passed ? "PASSED" : "FAILED") << endl;
}
