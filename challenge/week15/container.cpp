#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <set>
#include <map>
using namespace std;

int main() {
    vector<string> students = {
        "Kim", "Lee", "Park", "Kim", "Choi", "Lee"};

    queue<string> q;
    stack<string> st;
    set<string> s;
    map<string, int> m;

    // TODO 1 : 각 컨테이너에 데이터 저장
    for (auto& stds : students) {
        q.push(stds);
        st.push(stds);
        s.insert(stds);
        m[stds]++;
    }

    // TODO 2 : 각 컨테이너의 데이터를 출력
    cout << "[vector] 전체 신청 기록 " << endl;
    for (string stds : students)
        cout << stds << " ";
    cout << endl << endl;
    cout << "[queue] 신청 순서대로 처리 " << endl;
    while (!q.empty()) {
        cout << q.front() << " ";
        q.pop();
    }
    cout << endl << endl;
    cout << "[stack] 최근 신청부터 처리 " << endl;
    while (!st.empty()) {
        cout << st.top() << " ";
        st.pop();
    }
    cout << endl << endl;
    cout << "[set] 중복을 제외한 학생 명단 " << endl;
    for (string stds : s) {
        cout << stds << " ";
    }
    cout << endl << endl;
    cout << "[map] 학생별 신청 횟수" << endl;
    for (auto n : m)
        cout << n.first << " : " << n.second << endl;

    return 0;
}