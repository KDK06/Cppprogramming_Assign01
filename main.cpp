#include <iostream>
#include <string>
using namespace std;


class Student {
    string name;
    int score;
public:
    Student() { name = ""; score = 0; }
    Student(string name, int score) { this->name = name; this->score = score; }
    void set(string name, int score) { this->name = name; this->score = score; } 
    string info() { return name + "/" + to_string(score); }
    int getScore() { return score; }
    string getName() { return name; }
};


class StudentManager {
    Student* arr = NULL;
    int size = 0;
public:
    StudentManager(int size);
    ~StudentManager();
    void inputAll();
    void printAll();
    double average();
    int topIndex();
    int countInRange(int min, int max);
};


StudentManager::StudentManager(int size) {
    arr = new Student[size]; 
    this->size = size;
}


StudentManager::~StudentManager() {
    delete[] arr;
}


void StudentManager::inputAll() {
    for (int i = 0; i < this->size; i++) {
        string name; int score;
        cout << "[" << i << "] 이름 점수: ";
        cin >> name >> score;       
        arr[i].set(name, score);
    }
}


void StudentManager::printAll() {
    Student* p = arr;       
    for (int i = 0; i < size; i++) {
        cout << i << ") " << p->info() << "\n";
        p++;                      
    }
}


double StudentManager::average() {
    if (!arr || size == 0) return 0.0;
    long long sum = 0;
    for (int i = 0; i < size; i++) sum += arr[i].getScore();
    return (double)(sum) / size;
}

int StudentManager::topIndex() {
    if (!arr || size == 0) return -1;
    int idx = 0;
    for (int i = 1; i < size; i++) {
        if (arr[i].getScore() > arr[idx].getScore()) idx = i;
    }
    return idx;
}


int StudentManager::countInRange(int min, int max) {
    int count = 0;
    for (int i = 0; i < size; i++) {
        int s = arr[i].getScore();
        if (s >= min && s <= max) count++;
    }
    return count;
}


int main() {
    int n;
    cout << "학생 수? ";

    if (!(cin >> n)) return 0;

    StudentManager sm(n);

    while (true) {
        cout << "\n메뉴: 1)입력 2)전체출력 3)평균 4)1등 5)구간카운트 0)종료 > ";
        int cmd;
        if (!(cin >> cmd)) break;
        if (cmd == 0) {
            cout << "프로그램 종료\n";
            break;
        }
        else if (cmd == 1) {
            sm.inputAll();
        }
        else if (cmd == 2) {
            sm.printAll();  
        }
        else if (cmd == 3) {
            cout << "평균: " << sm.average() << "\n";
        }
        else if (cmd == 4) {
            int idx = sm.topIndex();
            if (idx < 0) cout << "데이터 없음\n";
            else cout << "1등 인덱스: " << idx << "\n";
        }
        else if (cmd == 5) {
            int a, b;
            cout << "구간 [min max]? ";
            cin >> a >> b;
            cout << "해당 구간 학생 수: " << sm.countInRange(a, b) << "\n";
        }
        else {
            cout << "잘못된 메뉴입니다.\n";
        }
    }
    return 0;
}
