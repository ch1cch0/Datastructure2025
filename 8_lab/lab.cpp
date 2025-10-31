#include <iostream>
#include <string>
#include <vector>
#include <numeric>
#include <iomanip>
#include <algorithm>

using namespace std;

struct Student {
    string name;        //이름
    vector<int> score;  //각 보고서의 점수
    vector<int> index;  //1~5 각 항목의 점수
    long indexed_score; //각 항목의 우선순위를 고려한 종합 점수

    Student (string n, vector<int> s, int prior[]) {
        //Student 구조체의 멤버 정의
        name = n; score = s;
        //score로부터 index를 추출
        index.push_back(count_if(score.begin(), score.end(), [](int x) {return x != 0;}));
        index.push_back(accumulate(score.begin(), score.end(), 0));
        
        int min = 100;
        for (int i : score) if (i < min && i != 0) min = i;
        index.push_back(min);
        index.push_back(*max_element(score.begin(), score.end()));
        index.push_back(count_if(score.begin(), score.end(), [](int x) {return x == 100;}));
        //index로부터 indexed_score를 추출, 우선순위 n에 대하여 1000^(5-n)*(해당 항목의 점수)를 합하여 우선순위를 고려한 종합 점수를 계산함
        indexed_score = 0;
        for (int i = 0; i < 5; i++) {
            indexed_score *= 1000;
            indexed_score += index[prior[i]-1];
        }
    }


};

int main () {
    int N, k;                   //N, k
    int prior[5];               //우선순위
    vector<Student> students;   //students

    //stdin1
    cin >> N >> k;
    for(int i = 0; i < 5; i++) {
        cin >> prior[i];
    }
    
    string name; 
    int score;

    //stdin2 -> student 구조체 형태로 저장
    for (int i = 0; i < N; i++) {
        cin >> name;
        vector<int> scores;
        for (int j = 0; j < k; j++) {
            cin >> score;
            scores.push_back(score);
        }
        students.push_back(Student(name, scores, prior));
    }

    //indexed score를 기준으로 정렬, indexed score가 같다면 name기준으로 정렬
    sort(students.begin(), students.end(), [](const Student& a, const Student& b) {
        if (a.indexed_score != b.indexed_score) return a.indexed_score > b.indexed_score;
        return a.name < b.name;
    });

    //정렬된 student 구조체의 name을 차례대로 출력
    for (int i = 0; i < N; i++) {
        cout << students[i].name << '\n';
    }
}