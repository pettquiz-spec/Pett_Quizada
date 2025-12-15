#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <limits>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <map>
#include <locale>

#ifdef _WIN32
    #define CLEAR "cls"
#else
    #define CLEAR "clear"
#endif

using namespace std;

// ============================================================================
// TRANSLATION SYSTEM
// ============================================================================

class TranslationManager {
private:
    map<string, map<string, string>> translations;
    string currentLanguage;
    vector<string> supportedLanguages = {"en", "fil", "jp", "th", "ch"};

public:
    TranslationManager() : currentLanguage("en") {}

    bool loadTranslations(const string& filename) {
        ifstream file(filename);
        if (!file) {
            cerr << "Warning: translations.txt not found. Using default English." << endl;
            return false;
        }

        string line;
        while (getline(file, line)) {
            if (line.empty() || line[0] == '#') continue;

            size_t firstPipe = line.find('|');
            if (firstPipe == string::npos) continue;

            string key = line.substr(0, firstPipe);
            string rest = line.substr(firstPipe + 1);

            size_t pos = 0;
            while (pos < rest.length()) {
                size_t nextPipe = rest.find('|', pos);
                if (nextPipe == string::npos) nextPipe = rest.length();

                string pair = rest.substr(pos, nextPipe - pos);
                size_t colonPos = pair.find(':');

                if (colonPos != string::npos) {
                    string lang = pair.substr(0, colonPos);
                    string text = pair.substr(colonPos + 1);
                    translations[key][lang] = text;
                }
                pos = nextPipe + 1;
            }
        }
        file.close();
        return true;
    }

    string get(const string& key) const {
        auto it = translations.find(key);
        if (it == translations.end()) {
            return key;
        }

        const auto& langMap = it->second;
        auto langIt = langMap.find(currentLanguage);
        if (langIt == langMap.end()) {
            auto fallback = langMap.find("en");
            if (fallback != langMap.end()) {
                return fallback->second;
            }
            return key;
        }
        return langIt->second;
    }

    void setLanguage(const string& lang) {
        if (find(supportedLanguages.begin(), supportedLanguages.end(), lang) != supportedLanguages.end()) {
            currentLanguage = lang;
        }
    }

    string getCurrentLanguage() const { return currentLanguage; }
};

TranslationManager translator;

void clearScreen() {
    system(CLEAR);
}

string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t");
    return str.substr(first, last - first + 1);
}

string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

string toUpper(string s) {
    transform(s.begin(), s.end(), s.begin(), ::toupper);
    return s;
}

string getLetterGrade(double percentage) {
    if (percentage >= 97) return "A+";
    else if (percentage >= 93) return "A";
    else if (percentage >= 90) return "A-";
    else if (percentage >= 87) return "B+";
    else if (percentage >= 83) return "B";
    else if (percentage >= 80) return "B-";
    else if (percentage >= 77) return "C+";
    else if (percentage >= 73) return "C";
    else if (percentage >= 70) return "C-";
    else if (percentage >= 67) return "D+";
    else if (percentage >= 63) return "D";
    else if (percentage >= 60) return "D-";
    else return "F";
}

double getGPA(const string& grade) {
    if (grade == "A+") return 4.0;
    else if (grade == "A") return 4.0;
    else if (grade == "A-") return 3.7;
    else if (grade == "B+") return 3.3;
    else if (grade == "B") return 3.0;
    else if (grade == "B-") return 2.7;
    else if (grade == "C+") return 2.3;
    else if (grade == "C") return 2.0;
    else if (grade == "C-") return 1.7;
    else if (grade == "D+") return 1.3;
    else if (grade == "D") return 1.0;
    else if (grade == "D-") return 0.7;
    else return 0.0;
}

struct Student {
    string username;
    string name;
    string password;
    string schoolID;
    int score;
};

struct Teacher {
    string username;
    string name;
    string password;
    string teacherID;
};

struct Question {
    string subject;
    string text;
    string optA, optB, optC, optD;
    string correct;
    string difficulty;
    int published;
};

vector<Student> students;
vector<Teacher> teachers;
vector<Question> questions;

void loadStudents() {
    ifstream file("students.txt");
    if (!file) return;
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string field;
        vector<string> fields;
        while (getline(ss, field, '|')) fields.push_back(field);
        if (fields.size() == 5) {
            Student s;
            s.username = fields[0];
            s.name = fields[1];
            s.password = fields[2];
            s.schoolID = fields[3];
            s.score = stoi(fields[4]);
            students.push_back(s);
        }
    }
    file.close();
}

void saveStudents() {
    ofstream file("students.txt");
    for (const auto& s : students) {
        file << s.username << "|" << s.name << "|" << s.password << "|" << s.schoolID << "|" << s.score << endl;
    }
    file.close();
}

void loadTeachers() {
    ifstream file("teachers.txt");
    if (!file) return;
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string field;
        vector<string> fields;
        while (getline(ss, field, '|')) fields.push_back(field);
        if (fields.size() == 4) {
            Teacher t;
            t.username = fields[0];
            t.name = fields[1];
            t.password = fields[2];
            t.teacherID = fields[3];
            teachers.push_back(t);
        }
    }
    file.close();
}

void saveTeachers() {
    ofstream file("teachers.txt");
    for (const auto& t : teachers) {
        file << t.username << "|" << t.name << "|" << t.password << "|" << t.teacherID << endl;
    }
    file.close();
}

void loadQuestions() {
    ifstream file("questions.txt");
    if (!file) return;
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string field;
        vector<string> fields;
        while (getline(ss, field, '|')) fields.push_back(field);
        if (fields.size() == 9) {
            Question q;
            q.subject = fields[0];
            q.text = fields[1];
            q.optA = fields[2];
            q.optB = fields[3];
            q.optC = fields[4];
            q.optD = fields[5];
            q.correct = fields[6];
            q.difficulty = fields[7];
            q.published = stoi(fields[8]);
            questions.push_back(q);
        }
    }
    file.close();

    if (questions.empty()) {
        questions.push_back({"Math", "What is 2 + 2?", "4", "3", "5", "1", "A", "Easy", 1});
        questions.push_back({"Math", "What is 5 * 3?", "15", "10", "20", "8", "A", "Easy", 1});
        questions.push_back({"Science", "What is H2O?", "Water", "Oxygen", "Hydrogen", "Acid", "A", "Easy", 1});
        questions.push_back({"Science", "Which planet has rings?", "Saturn", "Earth", "Mars", "Jupiter", "A", "Easy", 1});
        questions.push_back({"English", "What is a noun?", "Person, place, thing", "Action", "Describes", "Connects", "A", "Easy", 1});
        questions.push_back({"History", "Who was the first US President?", "George Washington", "Abraham Lincoln", "Thomas Jefferson", "John Adams", "A", "Easy", 1});
    }
}

void saveQuestions() {
    ofstream file("questions.txt");
    for (const auto& q : questions) {
        file << q.subject << "|" << q.text << "|" << q.optA << "|" << q.optB << "|" << q.optC << "|" << q.optD << "|" << q.correct << "|" << q.difficulty << "|" << q.published << endl;
    }
    file.close();
}

string getOption(const Question& q, char c) {
    if (c == 'A') return q.optA;
    if (c == 'B') return q.optB;
    if (c == 'C') return q.optC;
    if (c == 'D') return q.optD;
    return "";
}

bool registerStudent() {
    string username, name, password, schoolID;
    cout << translator.get("Username") << ": ";
    getline(cin, username);
    username = trim(username);
    if (username.empty()) {
        cout << translator.get("Empty Username") << endl;
        return false;
    }
    for (const auto& s : students) {
        if (s.username == username) {
            cout << translator.get("Username Exists") << endl;
            return false;
        }
    }
    cout << translator.get("Fullname") << ": ";
    getline(cin, name);
    name = trim(name);
    if (name.empty()) {
        cout << translator.get("Empty Name") << endl;
        return false;
    }
    cout << translator.get("Password") << ": ";
    getline(cin, password);
    if (password.empty()) {
        cout << translator.get("Empty Password") << endl;
        return false;
    }
    cout << translator.get("Schoolid") << ": ";
    getline(cin, schoolID);
    if (schoolID.empty()) {
        cout << translator.get("Empty Schoolid") << endl;
        return false;
    }
    Student newStudent = {username, name, password, schoolID, 0};
    students.push_back(newStudent);
    saveStudents();
    cout << translator.get("Registration Success") << endl;
    return true;
}

bool registerTeacher() {
    string username, name, password, teacherID;
    cout << translator.get("Username") << ": ";
    getline(cin, username);
    username = trim(username);
    if (username.empty()) {
        cout << translator.get("Empty Username") << endl;
        return false;
    }
    for (const auto& t : teachers) {
        if (t.username == username) {
            cout << translator.get("Username Exists") << endl;
            return false;
        }
    }
    cout << translator.get("Fullname") << ": ";
    getline(cin, name);
    name = trim(name);
    if (name.empty()) {
        cout << translator.get("Empty Name") << endl;
        return false;
    }
    cout << translator.get("Password") << ": ";
    getline(cin, password);
    if (password.empty()) {
        cout << translator.get("Empty Password") << endl;
        return false;
    }
    cout << translator.get("Teacherid") << ": ";
    getline(cin, teacherID);
    if (teacherID.empty()) {
        cout << translator.get("Empty Teacherid") << endl;
        return false;
    }
    Teacher newTeacher = {username, name, password, teacherID};
    teachers.push_back(newTeacher);
    saveTeachers();
    cout << translator.get("Teacher Registration Success") << endl;
    return true;
}

bool loginStudent(int& index) {
    string username, password;
    cout << translator.get("Username") << ": ";
    getline(cin, username);
    username = trim(username);
    cout << translator.get("Password") << ": ";
    getline(cin, password);
    for (size_t i = 0; i < students.size(); ++i) {
        if (students[i].username == username && students[i].password == password) {
            index = i;
            return true;
        }
    }
    cout << translator.get("Invalid Credentials") << endl;
    return false;
}

bool teacherLogin(int& index) {
    string username, password;
    cout << translator.get("Username") << ": ";
    getline(cin, username);
    username = trim(username);
    cout << translator.get("Password") << ": ";
    getline(cin, password);
    for (size_t i = 0; i < teachers.size(); ++i) {
        if (teachers[i].username == username && teachers[i].password == password) {
            index = i;
            return true;
        }
    }
    cout << translator.get("Invalid Credentials") << endl;
    return false;
}

string calculateOverallGrade(int totalScore) {
    if (totalScore == 0) return "N/A";
    int estimatedQuizzes = (totalScore / 7) + 1;
    double avgPercentage = (totalScore * 100.0) / (estimatedQuizzes * 10.0);
    if (avgPercentage > 100) avgPercentage = 100;
    return getLetterGrade(avgPercentage);
}

void showLeaderboard() {
    if (students.empty()) {
        cout << translator.get("NO Students") << endl;
        return;
    }
    vector<Student> sorted = students;
    sort(sorted.begin(), sorted.end(), [](const Student& a, const Student& b) {
        return a.score > b.score;
    });
    cout << "========================================" << endl;
    cout << "          " << translator.get("Leaderboard") << endl;
    cout << "========================================" << endl;
    for (size_t i = 0; i < min(size_t(5), sorted.size()); ++i) {
        string overallGrade = calculateOverallGrade(sorted[i].score);
        double gpa = (overallGrade != "N/A") ? getGPA(overallGrade) : 0.0;

        cout << "\n#" << (i + 1) << " - " << sorted[i].name << endl;
        cout << "    " << translator.get("Username") << ": " << sorted[i].username << endl;
        cout << "    " << translator.get("Schoolid") << ": " << sorted[i].schoolID << endl;
        cout << "    " << translator.get("Total Score") << ": " << sorted[i].score << " points" << endl;
        cout << "    " << translator.get("Grade") << ": " << overallGrade;
        if (overallGrade != "N/A") {
            cout << " (GPA: " << fixed << setprecision(2) << gpa << ")";
        }
        cout << endl;
    }
    cout << "\n========================================" << endl;
}

void takeQuiz(int studentIndex) {
    string subject, difficulty;
    cout << translator.get("Subject") << ": ";
    getline(cin, subject);
    subject = trim(subject);
    if (subject.empty()) {
        cout << translator.get("Invalid Subject") << endl;
        return;
    }
    cout << translator.get("Difficulty") << ": ";
    getline(cin, difficulty);
    difficulty = trim(difficulty);
    if (difficulty.empty()) {
        cout << translator.get("Invalid Difficulty") << endl;
        return;
    }

    string subj_lower = toLower(subject);
    string diff_lower = toLower(difficulty);

    vector<Question> quizQs;
    for (const auto& q : questions) {
        if (toLower(q.subject) == subj_lower && toLower(q.difficulty) == diff_lower && q.published == 1) {
            quizQs.push_back(q);
        }
    }
    if (quizQs.empty()) {
        cout << translator.get("No Questions") << endl;
        return;
    }
    random_shuffle(quizQs.begin(), quizQs.end());

    if (quizQs.size() > 10) {
        quizQs.resize(10);
    }

    int quizScore = 0;
    int hintsLeft = 3;
    int totalQs = quizQs.size();
    for (size_t i = 0; i < quizQs.size(); ++i) {
        const auto& q = quizQs[i];
        clearScreen();
        cout << translator.get("Quiz") << ": " << subject << " - " << difficulty << endl;
        cout << translator.get("Hints Left") << ": " << hintsLeft << endl;
        cout << translator.get("Question") << " " << (i + 1) << " of " << totalQs << ":" << endl;
        cout << q.text << endl;
        bool answered = false;
        if (toLower(q.difficulty) == "easy") {
            vector<char> remaining = {'A', 'B', 'C', 'D'};
            while (!answered) {
                for (auto c : remaining) {
                    string opt = getOption(q, c);
                    if (!opt.empty()) {
                        cout << c << ": " << opt << endl;
                    }
                }
                cout << translator.get("Answer") << " (A-D)"<<" " << translator.get("Or") <<" " << "H"<< " " << translator.get("for hint")<<": ";
                string input;
                getline(cin, input);
                input = trim(toUpper(input));
                if (input == "H") {
                    if (hintsLeft <= 0) {
                        cout << translator.get("No Hints") << endl;
                        string dummy;
                        getline(cin, dummy);
                        continue;
                    }
                    hintsLeft--;
                    vector<char> wrongs;
                    for (auto c : remaining) {
                        if (toUpper(q.correct) != string(1, c)) wrongs.push_back(c);
                    }
                    if (!wrongs.empty() && wrongs.size() > 1) {
                        int idx = rand() % wrongs.size();
                        char elim = wrongs[idx];
                        remaining.erase(remove(remaining.begin(), remaining.end(), elim), remaining.end());
                    }
                    clearScreen();
                    cout << translator.get("Quiz") << ": " << subject << " - " << difficulty << endl;
                    cout << translator.get("Hints Left") << ": " << hintsLeft << endl;
                    cout << translator.get("Question") << " " << (i + 1) << " of " << totalQs << ":" << endl;
                    cout << q.text << endl;
                    continue;
                }
                if (input.length() != 1 || find(remaining.begin(), remaining.end(), input[0]) == remaining.end()) {
                    cout << translator.get("Invalid Input") << endl;
                    string dummy;
                    getline(cin, dummy);
                    continue;
                }
                if (input[0] == toUpper(q.correct)[0]) {
                    quizScore++;
                    cout << translator.get("Correct") << endl;
                } else {
                    cout << translator.get("Wrong") << " " << q.correct << endl;
                }
                answered = true;
                string pause;
                getline(cin, pause);
            }
        } else {
            cout << translator.get("Answer") << ": ";
            string answer;
            getline(cin, answer);
            answer = trim(toLower(answer));
            string corr_lower = trim(toLower(q.correct));
            if (answer == corr_lower) {
                quizScore++;
                cout << translator.get("Correct") << endl;
            } else {
                cout << translator.get("Wrong") << " " << q.correct << endl;
            }
            string pause;
            getline(cin, pause);
        }
    }

    double percentage = (totalQs > 0) ? (quizScore * 100.0 / totalQs) : 0;
    string letterGrade = getLetterGrade(percentage);
    double gpa = getGPA(letterGrade);

    clearScreen();
    cout << fixed << setprecision(1);
    cout << "========================================" << endl;
    cout << "          " << translator.get("Quiz Results") << endl;
    cout << "========================================" << endl;
    cout << translator.get("Subject") << ": " << subject << " (" << difficulty << ")" << endl;
    cout << translator.get("Score") << ": " << quizScore << "/" << totalQs << endl;
    cout << translator.get("Percentage") << ": " << percentage << "%" << endl;
    cout << translator.get("Grade") << ": " << letterGrade << endl;
    cout << translator.get ("GPA equivalent")<<": " << gpa << endl;
    cout << "========================================" << endl;

    if (percentage >= 90) {
        cout << translator.get("Excellent") << endl;
    } else if (percentage >= 80) {
        cout << translator.get("Great") << endl;
    } else if (percentage >= 70) {
        cout << translator.get("Good") << endl;
    } else if (percentage >= 60) {
        cout << translator.get("Passing") << endl;
    } else {
        cout << translator.get("Review") << endl;
    }

    cout << translator.get("Total Cumulative Score Updated")<<": " << students[studentIndex].score << " -> ";
    students[studentIndex].score += quizScore;
    cout << students[studentIndex].score << endl;
    saveStudents();

    string cont;
    cout << translator.get("Press enter to continue");
    getline(cin, cont);
}

void studentMenu(int studentIndex) {
    string choice;
    while (true) {
        clearScreen();
        cout << translator.get("Welcome") << ", " << students[studentIndex].name << "!" << endl;
        cout << translator.get("Student Menu") << ":" << endl;
        cout << "1. " << translator.get("Take Quiz") << endl;
        cout << "2. " << translator.get("View Dashboard") << endl;
        cout << "3. " << translator.get("View Leaderboard") << endl;
        cout << "4. " << translator.get("Logout") << endl;
        cout << translator.get("Enter Choice") << ": ";
        getline(cin, choice);
        choice = trim(choice);
        if (choice == "1") {
            takeQuiz(studentIndex);
        } else if (choice == "2") {
            clearScreen();
            cout << "========================================" << endl;
            cout << "        " << translator.get("Dashboard") << endl;
            cout << "========================================" << endl;
            cout << translator.get("Name") << ": " << students[studentIndex].name << endl;
            cout << translator.get("Username") << ": " << students[studentIndex].username << endl;
            cout << translator.get("Schoolid") << ": " << students[studentIndex].schoolID << endl;
            cout << translator.get("Total Score") << ": " << students[studentIndex].score << " points" << endl;
            cout << "========================================" << endl;
            cout << "\n" << translator.get("Take Quizzes") << endl;
            cout<<translator.get("Press enter to continue");
            getline(cin, choice);
        } else if (choice == "3") {
            clearScreen();
            showLeaderboard();
            cout << "Press enter to continue...";
            getline(cin, choice);
        } else if (choice == "4") {
            cout << translator.get("Logout") << endl;
            break;
        } else {
            cout << translator.get("Invalid Choice") << endl;
            getline(cin, choice);
        }
    }
}

void addQuestion() {
    string subject, difficulty, text, optA, optB, optC, optD, correct;
    cout << translator.get("Subject") << ": ";
    getline(cin, subject);
    subject = trim(subject);
    cout << translator.get("Difficulty") << ": ";
    getline(cin, difficulty);
    difficulty = trim(difficulty);
    cout << translator.get("Question Text") << ": ";
    getline(cin, text);
    text = trim(text);
    if (text.empty()) {
        cout << translator.get("Empty Question") << endl;
        return;
    }
    if (toLower(difficulty) == "easy") {
        cout << translator.get("Option A") << ": ";
        getline(cin, optA);
        cout << translator.get("Option B") << ": ";
        getline(cin, optB);
        cout << translator.get("Option C") << ": ";
        getline(cin, optC);
        cout << translator.get("Option D") << ": ";
        getline(cin, optD);
        cout << translator.get("Correct Answer") << " (A-D): ";
        getline(cin, correct);
        correct = toUpper(trim(correct));
        if (correct.length() != 1 || correct[0] < 'A' || correct[0] > 'D') {
            cout << translator.get("Invalid Answer") << endl;
            return;
        }
    } else {
        cout << translator.get("Correct Answer") << ": ";
        getline(cin, correct);
        correct = trim(correct);
        if (correct.empty()) {
            cout << translator.get("Empty Answer") << endl;
            return;
        }
        optA = optB = optC = optD = "";
    }
    Question q = {subject, text, optA, optB, optC, optD, correct, difficulty, 0};
    questions.push_back(q);
    saveQuestions();
    cout << translator.get("Question Added") << endl;
}

void listQuestions() {
    if (questions.empty()) {
        cout << translator.get("No Questions") << endl;
        return;
    }
    for (size_t i = 0; i < questions.size(); ++i) {
        string status = questions[i].published ? "Published" : "Unpublished";
        string preview = questions[i].text.length() > 50 ? questions[i].text.substr(0, 50) + "..." : questions[i].text;
        cout << (i + 1) << ". " << questions[i].subject << " - " << questions[i].difficulty << " - [" << status << "] - " << preview << endl;
    }
}

void editQuestion() {
    listQuestions();
    if (questions.empty()) return;
    cout << translator.get("Question Number") << ": ";
    string numStr;
    getline(cin, numStr);
    int num;
    try {
        num = stoi(trim(numStr));
    } catch (...) {
        cout << translator.get("Invalid Number") << endl;
        return;
    }
    if (num < 1 || num > static_cast<int>(questions.size())) {
        cout << translator.get("Invalid Number") << endl;
        return;
    }
    Question& q = questions[num - 1];
    cout << translator.get("Subject") << ": ";
    getline(cin, q.subject);
    q.subject = trim(q.subject);
    cout << translator.get("Difficulty") << ": ";
    getline(cin, q.difficulty);
    q.difficulty = trim(q.difficulty);
    cout << translator.get("Question Text") << ": ";
    getline(cin, q.text);
    q.text = trim(q.text);
    if (q.text.empty()) {
        cout << translator.get("Empty Question") << endl;
        return;
    }
    if (toLower(q.difficulty) == "easy") {
        cout << translator.get("Option a") << ": ";
        getline(cin, q.optA);
        cout << translator.get("Option b") << ": ";
        getline(cin, q.optB);
        cout << translator.get("Option c") << ": ";
        getline(cin, q.optC);
        cout << translator.get("Option d") << ": ";
        getline(cin, q.optD);
        cout << translator.get("Correct Answer") << " (A-D): ";
        getline(cin, q.correct);
        q.correct = toUpper(trim(q.correct));
        if (q.correct.length() != 1 || q.correct[0] < 'A' || q.correct[0] > 'D') {
            cout << translator.get("Invalid Answer") << endl;
            return;
        }
    } else {
        cout << translator.get("Correct Answer") << ": ";
        getline(cin, q.correct);
        q.correct = trim(q.correct);
        if (q.correct.empty()) {
            cout << translator.get("Empty Answer") << endl;
            return;
        }
        q.optA = q.optB = q.optC = q.optD = "";
    }
    saveQuestions();
    cout << translator.get("Question Edited") << endl;
}

void deleteQuestion() {
    listQuestions();
    if (questions.empty()) return;
    cout << translator.get("Question Number") << ": ";
    string numStr;
    getline(cin, numStr);
    int num;
    try {
        num = stoi(trim(numStr));
    } catch (...) {
        cout << translator.get("Invalid Number") << endl;
        return;
    }
    if (num < 1 || num > static_cast<int>(questions.size())) {
        cout << translator.get("Invalid Number") << endl;
        return;
    }
    questions.erase(questions.begin() + num - 1);
    saveQuestions();
    cout << translator.get("Question Deleted") << endl;
}

void togglePublish() {
    listQuestions();
    if (questions.empty()) return;
    cout << translator.get("Question Number") << ": ";
    string numStr;
    getline(cin, numStr);
    int num;
    try {
        num = stoi(trim(numStr));
    } catch (...) {
        cout << translator.get("Invalid Number") << endl;
        return;
    }
    if (num < 1 || num > static_cast<int>(questions.size())) {
        cout << translator.get("Invalid Number") << endl;
        return;
    }
    questions[num - 1].published = 1 - questions[num - 1].published;
    saveQuestions();
    string status = questions[num - 1].published ? "Published" : "Unpublished";
    cout << translator.get("Question") << " " << status << "." << endl;
}

void viewStudentsScores() {
    if (students.empty()) {
        cout << translator.get("No Students") << endl;
        return;
    }
    cout << "========================================" << endl;
    cout << "        " << translator.get("Students Scores") << endl;
    cout << "========================================" << endl;
    for (const auto& s : students) {
        cout << translator.get("Name") << ": " << s.name << endl;
        cout << translator.get("Username") << ": " << s.username << endl;
        cout << translator.get("Schoolid") << ": " << s.schoolID << endl;
        cout << translator.get("Total Score") << ": " << s.score << " points" << endl;
        cout << "----------------------------------------" << endl;
    }
}
void removeStudent() {
    if (students.empty()) {
        cout << translator.get("No Students") << endl;
        return;
    }
    cout << translator.get("Students") << ":" << endl;
    for (size_t i = 0; i < students.size(); ++i) {
        cout << (i + 1) << ". " << students[i].name << " (" << students[i].username << ", ID: " << students[i].schoolID << ")" << endl;
    }
    cout << translator.get("Student Number") << ": ";
    string numStr;
    getline(cin, numStr);
    int num;
    try {
        num = stoi(trim(numStr));
    } catch (...) {
        cout << translator.get("Invalid Number") << endl;
        return;
    }
    if (num < 1 || num > static_cast<int>(students.size())) {
        cout << translator.get("Invalid Number") << endl;
        return;
    }
    string confirm;
    cout << translator.get("Confirm Remove") << " " << students[num - 1].name << "? (y/n): ";
    getline(cin, confirm);
    confirm = toLower(trim(confirm));

    // Accept 'y' or 'yes' in any language
    if (confirm == "y" || confirm == "yes" ||
        confirm == "oo" || confirm == "o" ||           // Filipino
        confirm == "はい" || confirm == "hai" ||        // Japanese
        confirm == "ใช่" || confirm == "chai" ||       // Thai
        confirm == "是" || confirm == "shi") {          // Chinese
        students.erase(students.begin() + num - 1);
        saveStudents();
        cout << translator.get("Student Removed") << endl;
    } else {
        cout << translator.get("Removal Cancelled") << endl;
    }
}

void teacherMenu(int teacherIndex) {
    string choice;
    while (true) {
        clearScreen();
        cout << translator.get("Teacher Panel") << " - " << translator.get("Welcome") << ", " << teachers[teacherIndex].name << "!" << endl;
        cout << "1. " << translator.get("Add Question") << endl;
        cout << "2. " << translator.get("Edit Question") << endl;
        cout << "3. " << translator.get("Delete Question") << endl;
        cout << "4. " << translator.get("Toggle Publish") << endl;
        cout << "5. " << translator.get("View Students Scores") << endl;
        cout << "6. " << translator.get("Remove Student") << endl;
        cout << "7. " << translator.get("View Leaderboard") << endl;
        cout << "8. " << translator.get("Logout") << endl;
        cout << translator.get("Enter Choice") << ": ";
        getline(cin, choice);
        choice = trim(choice);
        if (choice == "1") {
            addQuestion();
            cout<<translator.get("Press enter to continue");
            getline(cin, choice);
        } else if (choice == "2") {
            editQuestion();
            cout<<translator.get("Press enter to continue");
            getline(cin, choice);
        } else if (choice == "3") {
            deleteQuestion();
            cout<<translator.get("Press enter to continue");
            getline(cin, choice);
        } else if (choice == "4") {
            togglePublish();
            cout<< translator.get("Press enter to continue");
            getline(cin, choice);
        } else if (choice == "5") {
            clearScreen();
            viewStudentsScores();
            cout<<translator.get("Press enter to continue");
            getline(cin, choice);
        } else if (choice == "6") {
            removeStudent();
            cout << translator.get("Press enter to continue");
            getline(cin, choice);
        } else if (choice == "7") {
            clearScreen();
            showLeaderboard();
            cout << translator.get("Press enter to continue");
            getline(cin, choice);
        } else if (choice == "8") {
            cout << translator.get("Logout") << endl;
            break;
        } else {
            cout << translator.get("Invalid Choice") << endl;
            getline(cin, choice);
        }
    }
}

void selectLanguage() {
    clearScreen();
    cout << "=== SELECT LANGUAGE ===" << endl;
    cout << "1. English" << endl;
    cout << "2. Filipino" << endl;
    cout << "3. Japanese" << endl;
    cout << "4. Thai" << endl;
    cout << "5.Chinese" << endl;
    cout << "\nEnter Choice (1-5): ";
    string choice;
    getline(cin, choice);
    choice = trim(choice);

    if (choice == "1") translator.setLanguage("en");
    else if (choice == "2") translator.setLanguage("fil");
    else if (choice == "3") translator.setLanguage("jp");
    else if (choice == "4") translator.setLanguage("th");
    else if (choice == "5") translator.setLanguage("ch");
    else translator.setLanguage("en");
}

int main() {
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif
    setlocale(LC_ALL, "");

    srand(time(NULL));

    translator.loadTranslations("translations.txt");
    loadStudents();
    loadTeachers();
    loadQuestions();

    selectLanguage();

    string choice;
    while (true) {
        clearScreen();
        cout << translator.get("MENU") << endl;
        cout << "1. " << translator.get("Student Panel") << endl;
        cout << "2. " << translator.get("Teacher Panel") << endl;
        cout << "3. " << translator.get("Exit") << endl;
        cout << translator.get("Enter Choice") << ": ";
        getline(cin, choice);
        choice = trim(choice);
        if (choice == "1") {
            string subChoice;
            while (true) {
                clearScreen();
                cout << translator.get("Student Panel") << ":" << endl;
                cout << "1. " << translator.get("Register") << endl;
                cout << "2. " << translator.get("Login") << endl;
                cout << "3. " << translator.get("Back") << endl;
                cout << translator.get("Enter Choice") << ": ";
                getline(cin, subChoice);
                subChoice = trim(subChoice);
                if (subChoice == "1") {
                    registerStudent();
                    cout << translator.get("Press enter to continue");
                    getline(cin, subChoice);
                } else if (subChoice == "2") {
                    int index;
                    if (loginStudent(index)) {
                        studentMenu(index);
                    } else {
                        cout << translator.get("Press enter to continue");
                        getline(cin, subChoice);
                    }
                } else if (subChoice == "3") {
                    break;
                } else {
                    cout << translator.get("Invalid Choice") << endl;
                    getline(cin, subChoice);
                }
            }
        } else if (choice == "2") {
            string subChoice;
            while (true) {
                clearScreen();
                cout << translator.get("Teacher Panel") << ":" << endl;
                cout << "1. " << translator.get("Register") << endl;
                cout << "2. " << translator.get("Login") << endl;
                cout << "3. " << translator.get("Back") << endl;
                cout << translator.get("Enter Choice") << ": ";
                getline(cin, subChoice);
                subChoice = trim(subChoice);
                if (subChoice == "1") {
                    registerTeacher();
                    cout << translator.get("Press enter to continue");
                    getline(cin, subChoice);
                } else if (subChoice == "2") {
                    int index;
                    if (teacherLogin(index)) {
                        teacherMenu(index);
                    } else {
                        cout << translator.get("Press enter to continue");
                        getline(cin, subChoice);
                    }
                } else if (subChoice == "3") {
                    break;
                } else {
                    cout << translator.get("Invalid Choice") << endl;
                    getline(cin, subChoice);
                }
            }
        } else if (choice == "3") {
            cout << translator.get("Thank you") << endl;
            break;
        } else {
            cout << translator.get("Invalid Choice") << endl;
            getline(cin, choice);
        }
    }
    return 0;
}
