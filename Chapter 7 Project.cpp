#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

// Constants for the 20-question exam and the 70% passing threshold
const int NUM_QUESTIONS = 20;
const double PASSING_SCORE = 70.0;

// Function Prototypes as required by the modular design rubric
bool getAnswers(string filename, char answers[]);
int gradeExam(const char answerKey[], const char studentAnswers[], int missedIndices[]);
void writeReport(int totalMissed, const char answerKey[], const char studentAnswers[], const int missedIndices[]);

int main() {
    char correctAnswers[NUM_QUESTIONS];
    char studentAnswers[NUM_QUESTIONS];
    int missedIndices[NUM_QUESTIONS];

    // Load correct answers from file
    if (!getAnswers("CorrectAnswers.txt", correctAnswers)) {
        return 1;
    }

    // Load student answers from file
    if (!getAnswers("StudentAnswers.txt", studentAnswers)) {
        return 1;
    }

    // Compare the two arrays to find missed questions
    int totalMissed = gradeExam(correctAnswers, studentAnswers, missedIndices);

    // Output the formatted results to the console
    writeReport(totalMissed, correctAnswers, studentAnswers, missedIndices);

    return 0;
}

// Opens and validates file access before reading into the array
bool getAnswers(string filename, char answers[]) {
    ifstream inputFile(filename);

    if (!inputFile) {
        cout << "Error: Could not open file " << filename << endl;
        return false;
    }

    for (int i = 0; i < NUM_QUESTIONS; i++) {
        inputFile >> answers[i];
    }

    inputFile.close();
    return true;
}

// Compares parallel arrays and returns total number of errors
int gradeExam(const char answerKey[], const char studentAnswers[], int missedIndices[]) {
    int missedCount = 0;

    for (int i = 0; i < NUM_QUESTIONS; i++) {
        if (answerKey[i] != studentAnswers[i]) {
            missedIndices[missedCount] = i;
            missedCount++;
        }
    }
    return missedCount;
}

// Calculates percentage and displays the pass/fail report
void writeReport(int totalMissed, const char answerKey[], const char studentAnswers[], const int missedIndices[]) {
    int totalCorrect = NUM_QUESTIONS - totalMissed;
    double percentage = (static_cast<double>(totalCorrect) / NUM_QUESTIONS) * 100.0;

    cout << "Exam Report Details" << endl;
    cout << "Number questions missed: " << totalMissed << endl;

    if (totalMissed > 0) {
        cout << "Missed questions and correct answers:" << endl;
        cout << left << setw(10) << "Question"
            << setw(16) << "Correct Answer"
            << "Your Answer" << endl;

        for (int i = 0; i < totalMissed; i++) {
            int qIndex = missedIndices[i];
            cout << left << setw(10) << (qIndex + 1)
                << setw(16) << answerKey[qIndex]
                << studentAnswers[qIndex] << endl;
        }
    }

    cout << fixed << setprecision(2);
    cout << "Test score: " << percentage << "%" << endl;

    if (percentage >= PASSING_SCORE) {
        cout << "You passed the exam." << endl;
    }
    else {
        cout << "You failed the exam." << endl;
    }
}