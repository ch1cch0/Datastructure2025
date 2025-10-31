#include <iostream>
#include <queue>

using namespace std;

void print_queue(queue<int> q) {
    while(!q.empty()) {
        cout << q.front() << "\n";
        q.pop();
    }
}

int main() {
    int N;
    cin >> N;

    queue<int> oldMale;
    queue<int> oldFemale;
    queue<int> adultMale;
    queue<int> adultFemale;
    queue<int> child;

    int id, age;
    char sex;

    for(int i = 0; i < N; i++) {
        cin >> id >> age >> sex;

        if(age > 60)
            if(sex == 'M') oldMale.push(id);
            else oldFemale.push(id);

        else if(age > 15)
            if(sex == 'M') adultMale.push(id);
            else adultFemale.push(id);

        else child.push(id);
    }

    print_queue(oldMale);
    print_queue(oldFemale);
    print_queue(child);
    print_queue(adultFemale);
    print_queue(adultMale);
}